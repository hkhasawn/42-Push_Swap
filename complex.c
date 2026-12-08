/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salkhaso <salkhaso@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:38:35 by salkhaso          #+#    #+#             */
/*   Updated: 2026/03/03 00:52:24 by salkhaso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	complex_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	int	i;
	int	size;

	assign_index(a);
	i = 0;
	while (!is_sorted(a) || b->size > 0)
	{
		size = a->size;
		while (size--)
		{
			if (((a->top->index >> i) & 1) == 1)
				ra(a, ops);
			else
				pb(a, b, ops);
		}
		while (b->size > 0)
			pa(a, b, ops);
		i++;
	}
}
