/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:27:00 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 19:52:16 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

static long	ft_get_diff(t_dongle *dongle)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return ((now.tv_sec - dongle->last_released.tv_sec) * 1000 + (now.tv_usec
			- dongle->last_released.tv_usec) / 1000);
}

static void	ft_wait_cooldown(t_dongle *dongle, long diff, int dongle_cooldown)
{
	struct timespec	wait;
	struct timeval	now;
	long			remaining;

	gettimeofday(&now, NULL);
	remaining = dongle_cooldown - diff;
	wait.tv_sec = now.tv_sec + remaining / 1000;
	wait.tv_nsec = now.tv_usec * 1000 + (remaining % 1000) * 1000000;
	if (wait.tv_nsec >= 1000000000)
	{
		wait.tv_sec += 1;
		wait.tv_nsec -= 1000000000;
	}
	pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &wait);
}

static int	ft_try_take(t_dongle *dongle, t_request *request)
{
	int	coder_id;

	if (request->coder_id != dongle->queue[0].coder_id)
	{
		pthread_cond_wait(&dongle->cond, &dongle->mutex);
		return (0);
	}
	coder_id = ft_pop(dongle);
	ft_log(&dongle->shared->log_mutex, coder_id, "has taken a dongle",
		dongle->shared->start_time);
	pthread_cond_broadcast(&dongle->cond);
	return (1);
}

int	ft_take_dongle(t_dongle *dongle, int dongle_cooldown, t_request *request,
		char *scheduler)
{
	long	diff;

	pthread_mutex_lock(&dongle->mutex);
	if (strcmp(scheduler, "fifo") == 0)
		ft_enqueue_fifo(dongle, *request);
	else
		ft_enqueue_edf(dongle, *request);
	while (1)
	{
		if (simulation_finished(dongle->shared))
			return (pthread_mutex_unlock(&dongle->mutex), 0);
		diff = ft_get_diff(dongle);
		if (diff > dongle_cooldown && ft_try_take(dongle, request))
			break ;
		else if (diff <= dongle_cooldown)
			ft_wait_cooldown(dongle, diff, dongle_cooldown);
	}
	return (0);
}
