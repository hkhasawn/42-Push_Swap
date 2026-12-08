/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_ops.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:42:27 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/02 22:11:23 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_stack *a, t_ops *ops)
{
	if (!a || a->size < 2)
		return ;
	rrotate_stack(a);
	write(1, "rra\n", 4);
	if (ops)
	{
		ops->rra++;
		ops->total++;
	}
}

void	rrb(t_stack *b, t_ops *ops)
{
	if (!b || b->size < 2)
		return ;
	rrotate_stack(b);
	write(1, "rrb\n", 4);
	if (ops)
	{
		ops->rrb++;
		ops->total++;
	}
}

void	rrr(t_stack *a, t_stack *b, t_ops *ops)
{
	if (!a || !b || a->size < 2 || b->size < 2)
		return ;
	rrotate_stack(a);
	rrotate_stack(b);
	write(1, "rrr\n", 4);
	if (ops)
	{
		ops->rrr++;
		ops->total++;
	}
}

void	putnbr_fd(int n, int fd)
{
	char	c;

	if (n == -2147483648)
	{
		write(fd, "-2147483648", 11);
		return ;
	}
	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	if (n >= 10)
		putnbr_fd(n / 10, fd);
	c = (n % 10) + '0';
	write(fd, &c, 1);
}
