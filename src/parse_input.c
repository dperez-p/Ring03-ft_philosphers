/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 19:15:09 by dperez-p          #+#    #+#             */
/*   Updated: 2025/11/16 18:24:34 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Convert a string to a long integer with certains conditions */
static long	ft_atol(const char *s)
{
	long	res;

	res = 0;
	while ((*s == '+' || *s == 32 || (*s >= 9 && *s <= 13)))
		s++;
	if (*s == '-')
		return (0);
	if (!(*s >= '0' && *s <= '9'))
	{
		error_msg("Input Error: Digit values only");
		return (0);
	}
	while (*s >= '0' && *s <= '9')
		res = (res * 10) + (*s++ - '0');
	return (res);
}

/* Check if the input is within the valid integer range */
static long	check_int_range(t_data *data, char *av)
{
	long	input;

	input = ft_atol(av);
	if (input > INT_MAX)
	{
		error_msg("Input Error: the value cannot exceed 2147483647");
		data->error_flag = 1;
	}
	if (input < 1)
	{
		error_msg("Input Error: Positive values only");
		data->error_flag = 1;
	}
	return (input);
}

/*Define a functiion to parse the input converted to correct integer values*/
void	parse_input(t_data *data, char **av)
{
	data->philo_total = check_int_range(data, av[1]);
	if (data->philo_total > PHILO_MAX || data->philo_total < 1)
	{
		error_msg("Input Error: Total number of philos from 1 to 200");
		data->error_flag = 1;
	}
	data->time_to_die = check_int_range(data, av[2]) * 1000;
	data->time_to_eat = check_int_range(data, av[3]) * 1000;
	data->time_to_sleep = check_int_range(data, av[4]) * 1000;
	if ((data->time_to_die < 60000) || (data->time_to_sleep < 60000)
		|| (data->time_to_eat < 60000))
	{
		error_msg("Input Error: Each of the 'time to' need to exceed 60");
		data->error_flag = 1;
	}
	if (av[5])
		data->meals_total = check_int_range(data, av[5]);
	else
		data->meals_total = -1;
}
