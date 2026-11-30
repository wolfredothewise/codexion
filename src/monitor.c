/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:27:17 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 19:52:23 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

void	ft_log(pthread_mutex_t *log_mutex, int coder_id, char *message,
		struct timeval start_time)
{
	long			timestamp_in_ms;
	struct timeval	now;

	gettimeofday(&now, NULL);
	timestamp_in_ms = (now.tv_sec - start_time.tv_sec) * 1000 + (now.tv_usec
			- start_time.tv_usec) / 1000;
	pthread_mutex_lock(log_mutex);
	printf("%ld %d %s\n", timestamp_in_ms, coder_id, message);
	pthread_mutex_unlock(log_mutex);
}

long	ft_get_time_to_bourn(t_coder *coder)
{
	struct timeval	now;
	long			diff;

	gettimeofday(&now, NULL);
	pthread_mutex_lock(&coder->last_compile_mutex);
	diff = (now.tv_sec - coder->last_compile.tv_sec) * 1000 + (now.tv_usec
			- coder->last_compile.tv_usec) / 1000;
	pthread_mutex_unlock(&coder->last_compile_mutex);
	return (diff);
}

void	*ft_burned(t_monitor *monitor, int i)
{
	int	j;

	ft_log(&monitor->shared->log_mutex, monitor->list_of_coders[i].id,
		"burned out", monitor->shared->start_time);
	pthread_mutex_lock(&monitor->shared->end_mutex);
	monitor->shared->simulation_end = 1;
	pthread_mutex_unlock(&monitor->shared->end_mutex);
	j = 0;
	while (j < monitor->number_coders)
	{
		pthread_cond_broadcast(&monitor->list_of_coders[j].dongle_right->cond);
		pthread_cond_broadcast(&monitor->list_of_coders[j].dongle_left->cond);
		j++;
	}
	return ((void *)(intptr_t)-1);
}

static int	ft_check_coder(t_monitor *monitor, int i, int compiled)
{
	pthread_mutex_lock(&monitor->list_of_coders[i].last_compile_mutex);
	if (monitor->list_of_coders[i].times_compiled
		== monitor->list_of_coders[i].config->n_compiles_required)
		compiled++;
	pthread_mutex_unlock(&monitor->list_of_coders[i].last_compile_mutex);
	return (compiled);
}

void	*monitor_routine(void *arg)
{
	t_monitor	*monitor;
	long		diff;
	int			coders_that_compiled;
	int			i;

	monitor = (t_monitor *)arg;
	while (1)
	{
		ft_sleep_ms(6);
		i = 0;
		coders_that_compiled = 0;
		while (i < monitor->number_coders)
		{
			diff = ft_get_time_to_bourn(&monitor->list_of_coders[i]);
			coders_that_compiled = ft_check_coder(monitor, i,
					coders_that_compiled);
			if (coders_that_compiled == monitor->number_coders)
				return (NULL);
			if (diff > monitor->time_to_bournout)
				return (ft_burned(monitor, i));
			i++;
		}
	}
	return (NULL);
}
