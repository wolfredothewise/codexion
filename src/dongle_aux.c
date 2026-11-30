/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_aux.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:26:58 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 17:26:59 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

void	ft_sleep_ms(int ms)
{
	usleep(ms * 1000);
	return ;
}

int	simulation_finished(t_shared *shared)
{
	int	value;

	pthread_mutex_lock(&shared->end_mutex);
	value = shared->simulation_end;
	pthread_mutex_unlock(&shared->end_mutex);
	return (value);
}
