/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 19:45:33 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/30 13:06:52 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

/* Libraries */
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>

/* Custom macros */
# define PHILO_MAX 200

/* Structures */
typedef struct s_data	t_data;

/* Define mutex to use */
typedef pthread_mutex_t	t_mutex;

/* For each fork */
typedef struct s_fork
{
	t_mutex	fork_mutex;
	int		fork_id;
}	t_fork;
/* For each philo */
typedef struct s_philo
{
	int			philo_id;
	long		meal_count;
	bool		max_meals;
	long		meal_time;
	pthread_t	philo_thread;
	t_fork		*left_fork;
	t_fork		*right_fork;
	t_mutex		philo_mutex;
	t_data		*data;
}	t_philo;

/* Managing rules*/
typedef struct s_data
{
	long		philo_total;
	long		time_to_die;
	long		time_to_eat;
	long		time_to_sleep;
	long		meals_total;
	long		start_time;
	bool		end_time;
	bool		threadds_ready;
	bool		active_philos_count;
	bool		error_flag;
	pthread_t	death_cheack;
	t_fork		*forks_array;
	t_philo		*philos_array;
	t_mutex		acces_mutex;
	t_mutex		write_mutex;
}	t_data;

/* Representing philo status during a simulation and for print */
typedef enum e_status
{
	THINKING,
	TAKES_LEFTFORK,
	TAKES_RIGHTFORK,
	EATING,
	SLEEPING,
	DIEAD,
}	t_philo_status;

/* Units time for the duration with gettime*/
typedef enum e_time_unit
{
	SECOND,
	MILLISECONDS,
	MICROSECONDS,
}	t_time_unit;

/* Representing thread and mutex function for readbility */
typedef enum e_ftcode
{
	INIT,
	CREATE,
	LOCK,
	UNLOCK,
	JOIN,
	DETACH,
	DESTROY,
}	t_ftcode;

/* Function prototypes */
void	parse_input(t_data *data, char **av);
void	handle_mutex(t_mutex *mutex, t_ftcode data);
void	handle_thread(pthread_t *thread, void *(*routine)(void *),
			void *t_data, t_ftcode ftcode);
void	wait_all_threads(t_data *data);
void	active_thread_counter(t_mutex *mutex, long *count);
void	set_bool(t_mutex *mutex, bool *dst, bool value);
bool	get_bool(t_mutex *mutex, bool *value);

#endif