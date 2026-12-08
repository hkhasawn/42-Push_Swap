/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 21:50:45 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/03 21:50:57 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_ops(t_ops *ops)
{
	ops->sa = 0;
	ops->sb = 0;
	ops->ss = 0;
	ops->pa = 0;
	ops->pb = 0;
	ops->ra = 0;
	ops->rb = 0;
	ops->rr = 0;
	ops->rra = 0;
	ops->rrb = 0;
	ops->rrr = 0;
	ops->total = 0;
}

static void	init_all(t_stack *a, t_stack *b, t_ops *ops)
{
	init_stack(a);
	init_stack(b);
	init_ops(ops);
}

static void	run_strategy(t_stack *a, t_stack *b, t_conf conf, t_ops *ops)
{
	double	disorder;

	disorder = compute_disorder(a);
	if (conf.strategy == Adaptive && a->size <= 5)
		simple_sort(a, b, ops);
	else if (conf.strategy == Simple)
		simple_sort(a, b, ops);
	else if (conf.strategy == Medium)
		medium_sort(a, b, ops);
	else if (conf.strategy == Complex)
		complex_sort(a, b, ops);
	else
		adaptive_sort(a, b, disorder, ops);
	print_bench(conf, disorder, ops);
}

int	main(int ac, char **av)
{
	t_stack	a;
	t_stack	b;
	t_conf	conf;
	t_ops	ops;

	if (ac < 2)
		return (0);
	init_all(&a, &b, &ops);
	conf = read_flag(ac, av);
	parse_numbers(&a, ac, av, conf.start);
	check_duplicates(&a);
	if (!is_sorted(&a))
		run_strategy(&a, &b, conf, &ops);
	else
		print_bench(conf, compute_disorder(&a), &ops);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
