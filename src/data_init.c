/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 10:49:09 by dperez-p          #+#    #+#             */
/*   Updated: 2025/11/11 09:45:54 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Assigns left and right forks for each philo, alternating selecion */
static void	assign_forks(t_philo *philo, t_fork *fork_array, int philo_index)
{
	int	philo_total;

	philo_total = philo->data->philo_total;
	if (philo->philo_id % 2 != 0)
	{
		philo->left_fork = &fork_array[(philo_index + 1) % philo_total];
		philo->right_fork = &fork_array[(philo_index)];
	}
	if (philo->philo_id % 2 == 0)
	{
		philo->left_fork = &fork_array[philo_index];
		philo->right_fork = &fork_array[(philo_index + 1) % philo_total];
	}
}

/* Initialize each philo */
static void	philo_init(t_data *data)
{
	int		i;
	t_philo	*philo;

	i = 0;
	while (i < data->philo_total)
	{
		philo = data->philos_array + i;
		philo->philo_id = i + 1;
		philo->meal_count = 0;
		philo->max_meals = false;
		handle_mutex(&philo->philo_mutex, INIT);
		philo->data = data;
		assign_forks(philo, data->forks_array, i);
		i++;
	}
}

/* Threads to handle a singular philo */
void	*single_philo(void *index)
{
	t_philo	*philo;

	philo = (t_philo *)index;
	wait_all_threads(philo->data);
	set_long(&philo->philo_mutex, &philo->meal_time, gettime(MILLISECONDS));
	active_thread_counter(&philo->data->acces_mutex,
		&philo->data->active_philos_count);
	philo_status(TAKES_LEFTFORK, philo);
	while (!get_bool(&philo->data->acces_mutex, &philo->data->end_time))
		ft_usleep (200, philo->data);
	return (NULL);
}

/* Initialize data structure */
void	data_init(t_data *data)
{
	int	i;

	i = 0;

	data->end_time = false;
	data->threadds_ready = false;
	data->active_philos_count = 0;
	data->philos_array = malloc(sizeof(t_philo) * data->philo_total);
	data->forks_array = malloc(sizeof(t_fork) * data->philo_total);
	if (!data->philos_array || !data->forks_array)
	{
		error_msg("Memory allocation error for philos or forks array");
		data->error_flag = 1;
		return ;
	}
	while (i < data->philo_total)
	{
		handle_mutex(&data->forks_array[i].fork_mutex, INIT);
		data->forks_array[i].fork_id = i;
		i++;
	}
	philo_init(data);
}
