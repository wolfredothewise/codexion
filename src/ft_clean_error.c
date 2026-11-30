/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_clean_error.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:27:09 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 20:10:23 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

void	ft_free_all(t_dongle *list_dongle, t_coder *list_coder,
		t_monitor *monitor)
{
	int	i;

	i = 0;
	while (i < list_coder->config->number_coders)
	{
		pthread_mutex_destroy(&list_dongle[i].mutex);
		pthread_cond_destroy(&list_dongle[i].cond);
		free(list_dongle[i].queue);
		i++;
	}
	free(list_dongle);
	free(list_coder);
	free(monitor);
	return ;
}

int	ft_error_args(int *load_config)
{
	printf("Error: You must provide positive integer values\n");
	free(load_config);
	return (1);
}

int	ft_check_n_args(int argc)
{
	if (argc != 9)
	{
		printf("Error: Nº of arguments provided are not correct\n");
		return (0);
	}
	return (1);
}
