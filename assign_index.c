/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assign_index.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: salkhaso <salkhaso@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 21:38:02 by salkhaso          #+#    #+#             */
/*   Updated: 2026/03/02 22:37:32 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_index(t_stack *a)
{
	t_node	*curr;
	t_node	*tmp;
	int		i;

	i = 0;
	if (!a)
		return ;
	curr = a->top;
	while (curr)
	{
		tmp = a->top;
		i = 0;
		while (tmp)
		{
			if (curr->value > tmp->value)
				i++;
			tmp = tmp->next;
		}
		curr->index = i;
		curr = curr->next;
	}
}
