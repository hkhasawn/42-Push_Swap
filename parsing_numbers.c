/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_numbers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:41:30 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/02 21:41:31 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

static void	process_split(t_stack *a, char **split)
{
	int		j;
	int		tmp;
	t_node	*node;

	j = 0;
	while (split[j])
	{
		if (!is_valid_number(split[j]))
		{
			free_split(split);
			printerror();
		}
		tmp = ft_atoi(split[j]);
		node = new_node(tmp);
		add_back(a, node);
		j++;
	}
	free_split(split);
}

void	parse_numbers(t_stack *a, int ac, char **av, int start)
{
	int		i;
	char	**split;

	if (!a)
		return ;
	i = start;
	while (i < ac)
	{
		split = ft_split(av[i]);
		if (!split)
			printerror();
		process_split(a, split);
		i++;
	}
}

int	is_sorted(t_stack *a)
{
	t_node	*i;

	if (!a || a->size <= 1)
		return (1);
	i = a->top;
	while (i->next)
	{
		if (i->value > i->next->value)
			return (0);
		i = i->next;
	}
	return (1);
}
