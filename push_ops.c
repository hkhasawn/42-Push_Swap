/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:42:13 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/02 21:42:19 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !b || b->size == 0)
		return ;
	push_stack(b, a);
	write(1, "pa\n", 3);
	if (ops)
	{
		ops->pa++;
		ops->total++;
	}
}

void	pb(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !b || a->size == 0)
		return ;
	push_stack(a, b);
	write(1, "pb\n", 3);
	if (ops)
	{
		ops->pb++;
		ops->total++;
	}
}
