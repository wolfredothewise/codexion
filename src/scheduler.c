/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:27:21 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 17:27:22 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

int	ft_enqueue_fifo(t_dongle *dongle, t_request request)
{
	dongle->queue[dongle->queue_size] = request;
	dongle->queue_size++;
	return (0);
}

int	ft_enqueue_edf(t_dongle *dongle, t_request request)
{
	int	i;
	int	j;

	i = 0;
	while (i < dongle->queue_size
		&& dongle->queue[i].deadline <= request.deadline)
		i++;
	j = dongle->queue_size;
	while (j > i)
	{
		dongle->queue[j] = dongle->queue[j - 1];
		j--;
	}
	dongle->queue[i] = request;
	dongle->queue_size++;
	return (0);
}

int	ft_pop(t_dongle *dongle)
{
	int	pop;
	int	j;

	pop = dongle->queue[0].coder_id;
	j = 0;
	while (j < dongle->queue_size - 1)
	{
		dongle->queue[j] = dongle->queue[j + 1];
		j++;
	}
	dongle->queue_size--;
	return (pop);
}

long	ft_fifo_time(t_request *request)
{
	struct timeval	now;
	long			time_in_ms;

	gettimeofday(&now, NULL);
	time_in_ms = (now.tv_sec * 1000) + (now.tv_usec / 1000);
	request->timestamp = time_in_ms;
	return (time_in_ms);
}

long	ft_edf_deadline(struct timeval *last_compile, t_request *request,
		int time_to_bournout)
{
	struct timeval	now;
	long			deadline;
	long			last_compile_in_ms;

	gettimeofday(&now, NULL);
	last_compile_in_ms = (last_compile->tv_sec * 1000)
		+ (last_compile->tv_usec / 1000);
	deadline = last_compile_in_ms + time_to_bournout;
	request->deadline = deadline;
	return (deadline);
}
