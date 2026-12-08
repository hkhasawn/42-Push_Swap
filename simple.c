/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salkhaso <salkhaso@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:36:20 by salkhaso          #+#    #+#             */
/*   Updated: 2026/03/02 22:40:36 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_min(t_stack *a)
{
	t_node	*curr;
	int		curr_pos;
	int		min_pos;
	int		min_index;

	curr_pos = 0;
	min_pos = 0;
	min_index = a->top->index;
	curr = a->top;
	while (curr)
	{
		if (curr->index < min_index)
		{
			min_index = curr->index;
			min_pos = curr_pos;
		}
		curr_pos++;
		curr = curr->next;
	}
	return (min_pos);
}

void	simple_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	int	min_pos;
	int	steps;

	assign_index(a);
	while (a->size > 0)
	{
		min_pos = find_min(a);
		if (min_pos <= a->size / 2)
			while (min_pos--)
				ra(a, ops);
		else
		{
			steps = a->size - min_pos;
			while (steps--)
				rra(a, ops);
		}
		pb(a, b, ops);
	}
	while (b->size > 0)
		pa(a, b, ops);
}
