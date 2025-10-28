/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_mutex_threads.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dperez-p <dperez-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 12:16:44 by dperez-p          #+#    #+#             */
/*   Updated: 2025/10/28 13:05:36 by dperez-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Mutex error handling function */
static void	mutex_error_handle(int status, t_ftcode ftcode)
{
	if (status != 0 && (ftcode == LOCK || ftcode == UNLOCK
			|| ftcode == DESTROY || ftcode == INIT))
	{
		error_msg("Mutex operation error");
		return ;
	}
}

/* Thread error handling function */
static void	thread_error_handle(int status, t_ftcode ftcode)
{
	if (status != 0 && (ftcode == CREATE || ftcode == JOIN
			|| ftcode == DETACH))
	{
		error_msg("Thread operation error");
		return ;
	}
}

/* Mutex handling function */
void	handle_mutex(t_mutex *mutex, t_ftcode ftcode)
{
	if (ftcode == INIT)
		mutex_error_handle(pthread_mutex_init(mutex, NULL), ftcode);
	else if (ftcode == LOCK)
		mutex_error_handle(pthread_mutex_lock(mutex), ftcode);
	else if (ftcode == UNLOCK)
		mutex_error_handle(pthread_mutex_unlock(mutex), ftcode);
	else if (ftcode == DESTROY)
		mutex_error_handle(pthread_mutex_destroy(mutex), ftcode);
	else
	{
		error_msg("Code options: LOCK, UNLOCK, DESTROY, INIT");
		return ;
	}
}

/* Thread handling function */
void	handle_thread(pthread_t *thread, void *(*routine)(void *),
	void *t_data, t_ftcode ftcode)
{
	if (ftcode == CREATE)
		thread_error_handle(phthread_create(thread, NULL,
				routine, t_data), ftcode);
	else if (ftcode == JOIN)
		thread_error_handle(pthread_join(*thread, NULL), ftcode);
	else if (ftcode == DETACH)
		thread_error_handle(pthread_detach(*thread), ftcode);
	else
	{
		error_msg("Code options: CREATE, JOIN, DETACH");
		return ;
	}
}
