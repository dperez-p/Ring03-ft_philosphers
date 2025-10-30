/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 12:18:24 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/30 12:23:32 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	simulation(t_data *data)
{
	int	i;

	i = 0;
	if (data->meals_total == 0)
	{
		return ;
	}
	else if (data->philo_total == 1)
		handle_thread(&data->philos_array[0].philo_thread, single_philo)
	
}
