/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 18:08:17 by dperez-p          #+#    #+#             */
/*   Updated: 2025/11/16 19:49:17 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Print custom error message */
void	error_msg(const char *error_msg)
{
	printf(RED "%s\n" RESET, error_msg);
}

/* Create a malloc checking if fail */
void	*ft_malloc(size_t bytes)
{
	void	*retrieve;

	retrieve = malloc(bytes);
	if (!retrieve)
	{
		error_msg("Memory allocation error ");
		return (NULL);
	}
	return (retrieve);
}

/* Retrieve the current system time and returns it converted units */
long	gettime(t_time_unit time_unit)
{
	struct timeval	current_time;

	if (gettimeofday(&current_time, NULL) != 0)
	{
		error_msg("Error: getting time of day failed");
		return (1);
	}
	if (time_unit == MILLISECONDS)
		return (current_time.tv_sec * 1000 + current_time.tv_usec / 1000);
	else if (time_unit == MICROSECONDS)
		return (current_time.tv_sec * 1000000 + current_time.tv_usec);
	else if (time_unit == SECONDS)
		return (current_time.tv_sec + current_time.tv_usec / 1000000);
	else
	{
		error_msg("Invalid time unit specified");
		return (1);
	}
}

/* Function to accurately delay execution */
void	ft_usleep(long sleep_time, t_data *data)
{
	long	start;
	long	elapsed;
	long	remaining;

	start = gettime(MICROSECONDS);
	while (gettime(MICROSECONDS) - start < sleep_time)
	{
		if (get_bool(&data->acces_mutex, &data->end_time))
			break ;
		elapsed = gettime(MICROSECONDS) - start;
		remaining = sleep_time - elapsed;
		if (remaining > 10000)
			usleep(remaining / 2);
		else
			while ((gettime(MICROSECONDS) - start < sleep_time))
				;
	}
}

/* Function to free all memory */
void	free_matrix(t_data *data)
{
	t_philo	*philo;
	int		i;

	i = 0;
	while (i < data->philo_total)
	{
		philo = data->philos_array + i;
		handle_mutex(&philo->philo_mutex, DESTROY);
		i++;
	}
	handle_mutex(&data->write_mutex, DESTROY);
	handle_mutex(&data->acces_mutex, DESTROY);
	free(data->forks_array);
	free(data->philos_array);
}
