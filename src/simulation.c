/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 12:18:24 by dperez-p          #+#    #+#             */
/*   Updated: 2025/11/16 18:15:11 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Control "thiking" times before the new eating event */
static void	thinking(t_philo *philo, bool pre_simu)
{
	long	eating_time;
	long	sleeping_time;
	long	thinking_time;

	if (!pre_simu)
		philo_status(THINKING, philo);
	if (philo->data->philo_total % 2 == 0)
		return ;
	eating_time = philo->data->time_to_eat;
	sleeping_time = philo->data->time_to_sleep;
	thinking_time = (eating_time * 2) - sleeping_time;
	if (thinking_time < 0)
		thinking_time = 0;
	ft_usleep(thinking_time * 0.3, philo->data);
}

/* Sync the philos so they don't attempt forks at the same time,
	leading to deadlocks */
static void	synchronize_dining(t_philo *philo)
{
	if (philo->philo_id % 2 == 0)
		ft_usleep(30000, philo->data);
	else
		thinking(philo, true);
}

/* Simulates a philo's eating */
static void	eating(t_philo *philo)
{
	handle_mutex(&philo->left_fork->fork_mutex, LOCK);
	philo_status(TAKES_LEFTFORK, philo);
	handle_mutex(&philo->right_fork->fork_mutex, LOCK);
	philo_status(TAKES_RIGHTFORK, philo);
	set_long(&philo->philo_mutex, &philo->meal_time, gettime(MILLISECONDS));
	philo->meal_count++;
	philo_status(EATING, philo);
	ft_usleep(philo->data->time_to_eat, philo->data);
	if (philo->data->meals_total > 0 && philo->meal_count
		== philo->data->meals_total)
		set_bool(&philo->philo_mutex, &philo->max_meals, true);
	handle_mutex(&philo->left_fork->fork_mutex, UNLOCK);
	handle_mutex(&philo->right_fork->fork_mutex, UNLOCK);
}

/* function where current thread's/philo eats, sleeps or think */
static void	*philos_dining(void	*philo_data)
{
	t_philo	*philo;

	philo = (t_philo *)philo_data;
	wait_all_threads(philo->data);
	set_long(&philo->philo_mutex, &philo->meal_time, gettime(MILLISECONDS));
	active_thread_counter(&philo->data->acces_mutex,
		&philo->data->active_philos_count);
	synchronize_dining(philo);
	while (!get_bool(&philo->data->acces_mutex, &philo->data->end_time))
	{
		if (get_bool(&philo->philo_mutex, &philo->max_meals))
			break ;
		eating(philo);
		philo_status(SLEEPING, philo);
		ft_usleep(philo->data->time_to_sleep, philo->data);
		thinking(philo, false);
	}
	return (NULL);
}

/* Start the simulation following data struct */
void	simulation(t_data *data)
{
	int	i;

	i = 0;
	if (data->meals_total == 0)
		return ;
	else if (data->philo_total == 1)
		handle_thread(&data->philos_array[0].philo_thread, single_philo,
			&data->philos_array[0], CREATE);
	else
	{
		while (i < data->philo_total)
		{
			handle_thread(&data->philos_array[i].philo_thread, philos_dining,
				&data->philos_array[i], CREATE);
			i++;
		}
	}
	handle_thread(&data->death_check, death_confirm, data, CREATE);
	data->start_time = gettime(MILLISECONDS);
	set_bool(&data->acces_mutex, &data->threadds_ready, true);
	i = 0;
	while (i < data->philo_total)
		handle_thread(&data->philos_array[i++].philo_thread, NULL, NULL, JOIN);
	set_bool(&data->acces_mutex, &data->end_time, true);
	handle_thread(&data->death_check, NULL, NULL, JOIN);
}
