/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_status.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 12:41:22 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/30 12:55:00 by dperez-p         ###   ########.fr       */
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

	if (get_bool(&philo->philo_mutex))
	{
		/* code */
	}
	
}