/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_aux.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:26:53 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 19:52:09 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

void	ft_init_request(t_request *request, int id)
{
	memset(request, 0, sizeof(t_request));
	request->coder_id = id;
	request->timestamp = 0;
	request->deadline = 0;
	return ;
}

int	ft_compile_and_release(t_coder *coder)
{
	ft_log(&coder->shared->log_mutex, coder->id, "is compiling",
		coder->shared->start_time);
	pthread_mutex_lock(&coder->last_compile_mutex);
	gettimeofday(&coder->last_compile, NULL);
	pthread_mutex_unlock(&coder->last_compile_mutex);
	ft_sleep_ms(coder->config->time_to_compile);
	if (simulation_finished(coder->shared))
	{
		pthread_mutex_unlock(&coder->dongle_left->mutex);
		pthread_mutex_unlock(&coder->dongle_right->mutex);
		return (0);
	}
	gettimeofday(&coder->dongle_right->last_released, NULL);
	pthread_mutex_unlock(&coder->dongle_right->mutex);
	gettimeofday(&coder->dongle_left->last_released, NULL);
	pthread_mutex_unlock(&coder->dongle_left->mutex);
	return (1);
}

int	ft_post_compile_tasks(t_coder *coder)
{
	pthread_mutex_lock(&coder->last_compile_mutex);
	coder->times_compiled++;
	pthread_mutex_unlock(&coder->last_compile_mutex);
	ft_log(&coder->shared->log_mutex, coder->id, "is debugging",
		coder->shared->start_time);
	ft_sleep_ms(coder->config->time_to_debug);
	if (simulation_finished(coder->shared))
		return (0);
	ft_log(&coder->shared->log_mutex, coder->id, "is refactoring",
		coder->shared->start_time);
	ft_sleep_ms(coder->config->time_to_refactor);
	if (simulation_finished(coder->shared))
		return (0);
	return (1);
}
