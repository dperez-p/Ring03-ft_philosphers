/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 10:49:09 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/28 13:26:27 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	philo_init(t_data *data)
{
	int	i;
	t_philo	*philo;

	i = 0;
	while (i < data->philo_total)
	{
		philo = data->philos_array + i;
		philo->philo_id = i + 1;
		philo->meal_count = 0;
		philo->max_meals = false;
		
	}
	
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
