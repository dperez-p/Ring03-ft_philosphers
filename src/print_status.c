/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_status.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 18:05:45 by dperez-p          #+#    #+#             */
/*   Updated: 2025/11/09 17:10:23 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Print logs to the simulation */
void	philo_status(t_philo_status status, t_philo	*philo)
{
	long	elapsed;
	bool	end_time;

	elapsed = gettime(MILLISECONDS) - philo->data->start_time;
	if (get_bool(&philo->philo_mutex, &philo->max_meals))
		return ;
	else
	{
		handle_mutex(&philo->data->write_mutex, LOCK);
		end_time = get_bool(&philo->data->acces_mutex, &philo->data->end_time);
		if ((status == TAKES_LEFTFORK || status == TAKES_RIGHTFORK)
			&& !end_time)
			printf("%-6ld"" %d has taken a fork\n", elapsed, philo->philo_id);
		else if (status == EATING && !end_time)
			printf("%-6ld"GREEN" %d is eating\n"RESET,
				elapsed, philo->philo_id);
		else if (status == SLEEPING && !end_time)
			printf("%-6ld"" %d is sleeping\n", elapsed, philo->philo_id);
		else if (status == THINKING && !end_time)
			printf("%-6ld"" %d is thinking\n", elapsed, philo->philo_id);
		else if (status == DIED)
			printf(RED"%-6ld"" %d died\n"RESET, elapsed, philo->philo_id);
	}
	handle_mutex(&philo->data->write_mutex, UNLOCK);
}
