/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 19:18:55 by dperez-p          #+#    #+#             */
/*   Updated: 2025/11/17 17:52:54 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


int	main(int ac, char **av)
{
	t_data	data;

	data = (t_data){0};
	if (ac == 5 || ac == 6)
	{
		data.error_flag = 0;
		parse_input(&data, av);
		if (!data.error_flag)
		{
			data_init(&data);
			simulation(&data);
			free_matrix(&data);
		}
		else
			return (1);
	}
	else
		error_msg(RED"Input Error\n" RESET
			"Please enter: ./philo *number of philos* *time to die*"
			"*time to eat* *time to sleep* * max meals (Optional)*\n"
			"Example: ./philo 5 700 200 200 5");
	return (0);
}
