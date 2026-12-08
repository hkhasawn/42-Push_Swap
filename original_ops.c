/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   original_ops.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:41:21 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/02 21:41:22 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap_stack(t_stack *x)
{
	t_node	*a;
	t_node	*b;

	if (!x || x->size < 2)
		return ;
	a = x->top;
	b = a->next;
	a->next = b->next;
	b->next = a;
	x->top = b;
	if (x->size == 2)
		x->tail = a;
}

void	push_stack(t_stack *from, t_stack *to)
{
	t_node	*node;

	if (!from || !to || from->size == 0)
		return ;
	node = from->top;
	from->top = node->next;
	if (from->top == NULL)
		from->tail = NULL;
	from->size--;
	node->next = to->top;
	to->top = node;
	if (to->size == 0)
		to->tail = node;
	to->size++;
}

void	rotate_stack(t_stack *stack)
{
	t_node	*node;

	if (!stack || stack->size < 2)
		return ;
	node = stack->top;
	stack->top = node->next;
	stack->tail->next = node;
	stack->tail = node;
	node->next = NULL;
}

void	rrotate_stack(t_stack *stack)
{
	t_node	*prev;
	t_node	*last;

	if (!stack || stack->size < 2)
		return ;
	last = stack->tail;
	prev = stack->top;
	while (prev->next != stack->tail)
		prev = prev->next;
	prev->next = NULL;
	stack->tail = prev;
	last->next = stack->top;
	stack->top = last;
}
