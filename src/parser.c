/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhedo-ga <vhedo-ga <vhedo-ga@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:27:19 by vhedo-ga          #+#    #+#             */
/*   Updated: 2026/06/10 17:27:20 by vhedo-ga         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// metyer archivos parser
#include "../includes/codexion.h"

int	ft_isdigit(int c)
{
	if (!(c >= '0' && c <= '9'))
		return (0);
	return (1);
}

int	ft_isalldigits(char **argv)
{
	int	i;
	int	j;

	i = 1;
	while (argv[i] && i < 8)
	{
		j = 0;
		while (argv[i][j])
		{
			if (!ft_isdigit(argv[i][j]))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	ft_valid_args(char **argv)
{
	char	*scheduler;

	scheduler = argv[8];
	if (strcmp(scheduler, "fifo") != 0 && strcmp(scheduler, "edf") != 0)
	{
		printf("Invalid scheduler, its must be 'fifo' or 'edf'\n");
		return (1);
	}
	if (ft_isalldigits(argv))
	{
		printf("Error: The provided input its not a number\n");
		return (1);
	}
	return (0);
}
