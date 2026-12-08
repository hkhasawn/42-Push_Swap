/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_ops.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:42:47 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/02 21:42:48 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack *a, t_ops *ops)
{
	if (!a || a->size < 2)
		return ;
	rotate_stack(a);
	write(1, "ra\n", 3);
	if (ops)
	{
		ops->ra++;
		ops->total++;
	}
}

void	rb(t_stack *b, t_ops *ops)
{
	if (!b || b->size < 2)
		return ;
	rotate_stack(b);
	write(1, "rb\n", 3);
	if (ops)
	{
		ops->rb++;
		ops->total++;
	}
}

void	rr(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !b || a->size < 2 || b->size < 2)
		return ;
	rotate_stack(a);
	rotate_stack(b);
	write(1, "rr\n", 3);
	if (ops)
	{
		ops->rr++;
		ops->total++;
	}
}
