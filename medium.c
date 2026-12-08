/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 22:26:02 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/02 22:48:17 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_chunk_size(int size)
{
	if (size <= 100)
		return (20);
	return (45);
}

static int	find_index_pos(t_stack *b, int target)
{
	t_node	*curr;
	int		pos;

	curr = b->top;
	pos = 0;
	while (curr)
	{
		if (curr->index == target)
			return (pos);
		curr = curr->next;
		pos++;
	}
	return (-1);
}

static void	push_chunks(t_stack *a, t_stack *b, int chunk_size, t_ops *ops)
{
	int	current_limit;
	int	mid;

	current_limit = chunk_size;
	while (a->size > 0)
	{
		if (a->top->index < current_limit)
		{
			pb(a, b, ops);
			mid = current_limit - (chunk_size / 2);
			if (b->top->index < mid)
				rb(b, ops);
		}
		else
			ra(a, ops);
		if (b->size >= current_limit)
			current_limit += chunk_size;
	}
}

static void	return_chunks(t_stack *a, t_stack *b, t_ops *ops)
{
	int	target_max;
	int	pos;

	target_max = b->size - 1;
	while (b->size > 0)
	{
		pos = find_index_pos(b, target_max);
		if (pos <= b->size / 2)
			while (b->top->index != target_max)
				rb(b, ops);
		else
			while (b->top->index != target_max)
				rrb(b, ops);
		pa(a, b, ops);
		target_max--;
	}
}

void	medium_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	int	chunk_size;

	assign_index(a);
	chunk_size = get_chunk_size(a->size);
	push_chunks(a, b, chunk_size, ops);
	return_chunks(a, b, ops);
}
