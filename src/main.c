/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:26:46 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 17:27:49 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

void	ft_start_coders(t_coder *list_coder, t_configuration *config,
	t_monitor *monitor)

{
	pthread_t	*list_thread_coders;
	pthread_t	monitor_thread;
	int			i;

	list_thread_coders = malloc(sizeof(pthread_t) * config->number_coders);
	pthread_create(&monitor_thread, NULL, monitor_routine, (void *)monitor);
	i = 0;
	while (i < config->number_coders)
	{
		pthread_create(&list_thread_coders[i], NULL, coder_routine,
			(void *)&list_coder[i]);
		i++;
	}
	i = 0;
	while (i < config->number_coders)
	{
		pthread_join(list_thread_coders[i], NULL);
		i++;
	}
	pthread_join(monitor_thread, NULL);
	free(list_thread_coders);
	return ;
}

int	main(int argc, char **argv)
{
	t_configuration	config;
	t_dongle		*list_dongle;
	t_coder			*list_coder;
	t_monitor		*monitor;
	t_shared		shared;

	if (!ft_check_n_args(argc))
		return (1);
	if (ft_valid_args(argv))
		return (1);
	if (ft_load_config(argv, &config))
		return (1);
	ft_init_shared_mutex(&shared, argv[8]);
	list_dongle = ft_init_dongles(&config, &shared);
	list_coder = ft_init_coders(&config, list_dongle, &shared);
	monitor = ft_load_monitor(list_coder, &config, argv[8], &shared);
	ft_start_coders(list_coder, &config, monitor);
	ft_free_all(list_dongle, list_coder, monitor);
	return (0);
}
