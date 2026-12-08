/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flags.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salkhaso <salkhaso@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:37:56 by salkhaso          #+#    #+#             */
/*   Updated: 2026/03/02 21:37:57 by salkhaso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_conf	init_falgs(void)
{
	t_conf	flag;

	flag.strategy = Adaptive;
	flag.bench = 0;
	flag.start = 0;
	return (flag);
}

static int	parse_strategy(char *flag, t_conf *conf, int chosen)
{
	if (ft_strcmp(flag, "--simple") == 0)
		conf->strategy = Simple;
	else if (ft_strcmp(flag, "--medium") == 0)
		conf->strategy = Medium;
	else if (ft_strcmp(flag, "--complex") == 0)
		conf->strategy = Complex;
	else if (ft_strcmp(flag, "--adaptive") == 0)
		conf->strategy = Adaptive;
	else
		return (-1);
	if (chosen)
		printerror();
	return (1);
}

static int	parse_one_flag(char *flag, t_conf *conf, int chosen)
{
	int	res;

	if (ft_strcmp(flag, "--bench") == 0)
	{
		conf->bench = 1;
		return (chosen);
	}
	res = parse_strategy(flag, conf, chosen);
	if (res == -1)
		printerror();
	return (res);
}

t_conf	read_flag(int ac, char **av)
{
	int		i;
	int		chosen;
	t_conf	conf;

	i = 1;
	chosen = 0;
	conf = init_falgs();
	while (i < ac && av[i][0] == '-' && av[i][1] == '-')
	{
		chosen = parse_one_flag(av[i], &conf, chosen);
		i++;
	}
	if (i == ac)
		printerror();
	conf.start = i;
	return (conf);
}
