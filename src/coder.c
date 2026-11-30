/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:26:56 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 17:26:57 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

int	ft_even_coder(t_coder *coder, t_request *request)
{
	ft_take_dongle(coder->dongle_right, coder->config->dongle_cooldown, request,
		coder->shared->scheduler);
	if (coder->dongle_right == coder->dongle_left)
	{
		simulation_finished(coder->shared);
		pthread_mutex_unlock(&coder->dongle_right->mutex);
		return (0);
	}
	ft_take_dongle(coder->dongle_left, coder->config->dongle_cooldown, request,
		coder->shared->scheduler);
	if (simulation_finished(coder->shared))
	{
		pthread_mutex_unlock(&coder->dongle_left->mutex);
		pthread_mutex_unlock(&coder->dongle_right->mutex);
		return (0);
	}
	return (1);
}

int	ft_odd_coder(t_coder *coder, t_request *request)
{
	ft_take_dongle(coder->dongle_left, coder->config->dongle_cooldown, request,
		coder->shared->scheduler);
	if (coder->dongle_right == coder->dongle_left)
	{
		simulation_finished(coder->shared);
		pthread_mutex_unlock(&coder->dongle_left->mutex);
		return (0);
	}
	ft_take_dongle(coder->dongle_right, coder->config->dongle_cooldown, request,
		coder->shared->scheduler);
	if (simulation_finished(coder->shared))
	{
		pthread_mutex_unlock(&coder->dongle_left->mutex);
		pthread_mutex_unlock(&coder->dongle_right->mutex);
		return (0);
	}
	return (1);
}

int	ft_choose_coder(t_coder *coder, t_request *request)
{
	if (coder->id % 2 == 0)
	{
		if (ft_even_coder(coder, request) == 0)
			return (0);
	}
	else
	{
		if (ft_odd_coder(coder, request) == 0)
			return (0);
	}
	return (1);
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	t_request	request;

	coder = (t_coder *)arg;
	ft_init_request(&request, coder->id);
	while (!simulation_finished(coder->shared)
		&& coder->times_compiled < coder->config->n_compiles_required)
	{
		if (strcmp(coder->shared->scheduler, "fifo") == 0)
			ft_fifo_time(&request);
		else
			ft_edf_deadline(&coder->last_compile, &request,
				coder->config->time_to_bournout);
		if (ft_choose_coder(coder, &request) == 0)
			return (NULL);
		if (ft_compile_and_release(coder) == 0)
			return (NULL);
		if (ft_post_compile_tasks(coder) == 0)
			return (NULL);
	}
	return (NULL);
}
