/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_structs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:27:11 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 17:27:12 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

t_monitor	*ft_load_monitor(t_coder *list_coder, t_configuration *config,
		char *scheduler, t_shared *shared)
{
	t_monitor	*monitor;

	monitor = malloc(sizeof(t_monitor));
	monitor->list_of_coders = list_coder;
	monitor->scheduler = scheduler;
	monitor->time_to_bournout = config->time_to_bournout;
	monitor->number_coders = config->number_coders;
	monitor->shared = shared;
	monitor->shared->scheduler = scheduler;
	return (monitor);
}

int	ft_load_config(char **argv, t_configuration *config)
{
	int	*load_config;
	int	i;

	load_config = malloc(sizeof(int) * 8);
	i = 1;
	while (i < 8)
	{
		load_config[i] = atoi(argv[i]);
		if (i == 7 && load_config[i] == 0)
			break ;
		if (load_config[i] <= 0)
			return (ft_error_args(load_config));
		i++;
	}
	config->number_coders = load_config[1];
	config->time_to_bournout = load_config[2];
	config->time_to_compile = load_config[3];
	config->time_to_debug = load_config[4];
	config->time_to_refactor = load_config[5];
	config->n_compiles_required = load_config[6];
	config->dongle_cooldown = load_config[7];
	config->bornout = 0;
	free(load_config);
	return (0);
}

t_dongle	*ft_init_dongles(t_configuration *config, t_shared *shared)
{
	t_dongle	*list_dongle;
	int			i;

	list_dongle = calloc(config->number_coders, sizeof(t_dongle));
	i = 0;
	while (i < config->number_coders)
	{
		pthread_mutex_init(&list_dongle[i].mutex, NULL);
		pthread_cond_init(&list_dongle[i].cond, NULL);
		list_dongle[i].shared = shared;
		list_dongle[i].queue = calloc(config->number_coders, sizeof(t_request));
		list_dongle[i].last_released.tv_sec = 0;
		list_dongle[i].last_released.tv_usec = 0;
		i++;
	}
	return (list_dongle);
}

t_coder	*ft_init_coders(t_configuration *config, t_dongle *list_dongle,
		t_shared *shared)
{
	t_coder	*list_coder;
	int		i;

	list_coder = malloc(sizeof(t_coder) * config->number_coders);
	i = 0;
	while (i < config->number_coders)
	{
		pthread_mutex_init(&list_coder[i].last_compile_mutex, NULL);
		list_coder[i].id = i + 1;
		list_coder[i].times_compiled = 0;
		list_coder[i].dongle_left = &list_dongle[i];
		list_coder[i].dongle_right = &list_dongle[(i + 1)
			% config->number_coders];
		list_coder[i].config = config;
		list_coder[i].shared = shared;
		gettimeofday(&list_coder[i].last_compile, NULL);
		i++;
	}
	return (list_coder);
}

void	ft_init_shared_mutex(t_shared *shared, char *scheduler)
{
	shared->simulation_end = 0;
	shared->scheduler = scheduler;
	pthread_mutex_init(&shared->end_mutex, NULL);
	pthread_mutex_init(&shared->log_mutex, NULL);
	gettimeofday(&shared->start_time, NULL);
	return ;
}
