/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_status.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 12:41:22 by dperez-p          #+#    #+#             */
/*   Updated: 2025/11/14 18:51:19 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


/* Implements a "busy-wait" loop waiting for all threads ready */
void	wait_all_threads(t_data *data)
{
	while (!get_bool(&data->acces_mutex, &data->threadds_ready))
		;
}

/* Increment count of active philos in t_data */
void	active_thread_counter(t_mutex *mutex, long *count)
{
	handle_mutex(mutex, LOCK);
	(*count)++;
	handle_mutex(mutex, UNLOCK);
}

/* Check if the philo has died on the elapsed time since their last meal */
static bool	philo_died(t_philo *philo)
{
	long	elapsed;
	long	dying_time;

	if (get_bool(&philo->philo_mutex, &philo->max_meals))
		return (false);
	elapsed = gettime(MILLISECONDS) - get_long(&philo->philo_mutex,
			&philo->meal_time);
	dying_time = philo->data->time_to_die / 1000;
	if (elapsed > dying_time)
		return (true);
	return (false);
}

/* Check if all threads arer running and active */
static bool	all_philos_actives(t_mutex *mutex, long *threads, long philo_total)
{
	bool	value;

	value = false;
	handle_mutex(mutex, LOCK);
	if (*threads == philo_total)
		value = true;
	handle_mutex(mutex, UNLOCK);
	return (value);
}

/* Separate threads to confirm a death, update end time and print */
void	*death_confirm(void *philo_data)
{
	int		i;
	t_data	*data;

	data = (t_data *)philo_data;
	while (!all_philos_actives(&data->acces_mutex,
			&data->active_philos_count, data->philo_total))
		;
	while (!get_bool(&data->acces_mutex, &data->end_time))
	{
		i = 0;
		while (i < data->philo_total && !get_bool(&data->acces_mutex,
				&data->end_time))
		{
			if (philo_died(data->philos_array + i))
			{
				set_bool(&data->acces_mutex, &data->end_time, true);
				philo_status(DIED, data->philos_array + i);
			}
			i++;
		}
	}
	return (NULL);
}
