/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_ops.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:42:36 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/02 21:42:37 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_stack *a, t_ops *ops)
{
	if (!a || a->size < 2)
		return ;
	swap_stack(a);
	write(1, "sa\n", 3);
	if (ops)
	{
		ops->sa++;
		ops->total++;
	}
}

void	sb(t_stack *b, t_ops *ops)
{
	if (!b || b->size < 2)
		return ;
	swap_stack(b);
	write(1, "sb\n", 3);
	if (ops)
	{
		ops->sb++;
		ops->total++;
	}
}

void	ss(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !b || a->size < 2 || b->size < 2)
		return ;
	swap_stack(a);
	swap_stack(b);
	write(1, "ss\n", 3);
	if (ops)
	{
		ops->ss++;
		ops->total++;
	}
}
