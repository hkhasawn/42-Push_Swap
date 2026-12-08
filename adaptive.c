/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 00:57:36 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/03 00:57:43 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive_sort(t_stack *a, t_stack *b, double disorder, t_ops *ops)
{
	if (disorder < 0.2)
		simple_sort(a, b, ops);
	else if (disorder < 0.5)
		medium_sort(a, b, ops);
	else
		complex_sort(a, b, ops);
}
