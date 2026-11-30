/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 18:43:42 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 19:51:48 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_shared
{
	int				simulation_end;
	struct timeval	start_time;
	pthread_mutex_t	end_mutex;
	pthread_mutex_t	log_mutex;
	char			*scheduler;
}	t_shared;

typedef struct s_request
{
	int		coder_id;
	long	timestamp;
	long	deadline;
}	t_request;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	struct timeval	last_released;
	t_request		*queue;
	int				queue_size;
	int				queue_capacity;
	t_shared		*shared;
}	t_dongle;

typedef struct s_configuration
{
	int	number_coders;
	int	time_to_bournout;
	int	time_to_compile;
	int	time_to_debug;
	int	time_to_refactor;
	int	n_compiles_required;
	int	dongle_cooldown;
	int	bornout;
}	t_configuration;

typedef struct s_coder
{
	int				id;
	int				times_compiled;
	struct timeval	last_compile;
	pthread_mutex_t	last_compile_mutex;
	t_dongle		*dongle_left;
	t_dongle		*dongle_right;
	t_configuration	*config;
	t_shared		*shared;
}	t_coder;

typedef struct s_monitor
{
	t_coder		*list_of_coders;
	char		*scheduler;
	int			time_to_bournout;
	int			number_coders;
	t_shared	*shared;
}	t_monitor;

int			main(int argc, char **argv);
void		ft_start_coders(t_coder *list_coder,
				t_configuration *config, t_monitor *monitor);

int			ft_isdigit(int c);
int			ft_isalldigits(char **argv);
int			ft_valid_args(char **argv);

int			ft_load_config(char **argv, t_configuration *config);
t_monitor	*ft_load_monitor(t_coder *list_coder,
				t_configuration *config, char *scheduler,
				t_shared *shared);
t_dongle	*ft_init_dongles(t_configuration *config, t_shared *shared);
t_coder		*ft_init_coders(t_configuration *config,
				t_dongle *list_dongle, t_shared *shared);
void		ft_init_shared_mutex(t_shared *shared, char *scheduler);

void		ft_free_all(t_dongle *list_dongle,
				t_coder *list_coder, t_monitor *monitor);
int			ft_error_args(int *load_config);
int			ft_check_n_args(int argc);

void		*monitor_routine(void *arg);
long		ft_get_time_to_bourn(t_coder *coder);
void		*ft_burned(t_monitor *monitor, int i);
void		ft_log(pthread_mutex_t *log_mutex, int coder_id,
				char *message, struct timeval start_time);

void		*coder_routine(void *arg);
int			ft_choose_coder(t_coder *coder, t_request *request);
int			ft_odd_coder(t_coder *coder, t_request *request);
int			ft_even_coder(t_coder *coder, t_request *request);

void		ft_init_request(t_request *request, int id);
int			ft_compile_and_release(t_coder *coder);
int			ft_post_compile_tasks(t_coder *coder);

int			ft_enqueue_fifo(t_dongle *dongle, t_request request);
int			ft_enqueue_edf(t_dongle *dongle, t_request request);
int			ft_pop(t_dongle *dongle);
long		ft_fifo_time(t_request *request);
long		ft_edf_deadline(struct timeval *last_compile,
				t_request *request, int time_to_bournout);

int			ft_take_dongle(t_dongle *dongle, int dongle_cooldown,
				t_request *request, char *scheduler);

int			simulation_finished(t_shared *shared);
void		ft_sleep_ms(int ms);

#endif