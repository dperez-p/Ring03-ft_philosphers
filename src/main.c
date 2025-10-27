/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 19:18:55 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/27 19:31:35 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
//Skeletón of philosphers

int	main(int ac, char **av)
{
	t_data	data;

	if (ac == 5 || ac == 6)
	{
		/* code */
	}
	
}
//parse inputs
	//convert each "timte_to" inputs to milliseconds
	//Hanle input errors
	//Handle the optional input of the total meals a philo must eat

// initialize data
	//malloc an array of philosphers
	//initialize the philo data
	//initialize mutex before use

//malloc an array of forsk
	//initialize each fork mutex before use
	//assign left and right forks for each philo
	//Handle a single philo thread

//Execute the simulation
	//Create a thread for each philo
	//Create a thread for check for deaths

	//Syncronise the philos eating to avoid deadlock/resouce contention
		//Numbererd philos eat while odds wait, and alternate
		//utilize delay mechanism like usleep() to avoid busy waiting

	//pinr tot the STDOUT the philo states with their timestamps
	//use pthread_join to wait for all threads to complete execution.

	//clean and free things to avoid memory leaks