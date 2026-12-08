/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 22:07:26 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/02 22:08:01 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_percentage(double disorder)
{
	int	value;

	value = (int)(disorder * 10000);
	putnbr_fd(value / 100, 2);
	write(2, ".", 1);
	if ((value % 100) < 10)
		write(2, "0", 1);
	putnbr_fd(value % 100, 2);
	write(2, "%\n", 2);
}

static void	print_strategy(t_conf conf, double disorder)
{
	putstr_fd("[bench] strategy: ", 2);
	if (conf.strategy == Simple)
		putstr_fd("Simple / O(n^2)\n", 2);
	else if (conf.strategy == Medium)
		putstr_fd("Medium / O(n√n)\n", 2);
	else if (conf.strategy == Complex)
		putstr_fd("Complex / O(n log n)\n", 2);
	else if (disorder < 0.2)
		putstr_fd("Adaptive / O(n)\n", 2);
	else if (disorder < 0.5)
		putstr_fd("Adaptive / O(n√n)\n", 2);
	else
		putstr_fd("Adaptive / O(n log n)\n", 2);
}

static void	print_ops_part1(t_ops *ops)
{
	putstr_fd("[bench] total_ops: ", 2);
	putnbr_fd(ops->total, 2);
	write(2, "\n", 1);
	putstr_fd("[bench] sa: ", 2);
	putnbr_fd(ops->sa, 2);
	putstr_fd(" sb: ", 2);
	putnbr_fd(ops->sb, 2);
	putstr_fd(" ss: ", 2);
	putnbr_fd(ops->ss, 2);
	putstr_fd(" pa: ", 2);
	putnbr_fd(ops->pa, 2);
	putstr_fd(" pb: ", 2);
	putnbr_fd(ops->pb, 2);
	write(2, "\n", 1);
}

static void	print_ops_part2(t_ops *ops)
{
	putstr_fd("[bench] ra: ", 2);
	putnbr_fd(ops->ra, 2);
	putstr_fd(" rb: ", 2);
	putnbr_fd(ops->rb, 2);
	putstr_fd(" rr: ", 2);
	putnbr_fd(ops->rr, 2);
	putstr_fd(" rra: ", 2);
	putnbr_fd(ops->rra, 2);
	putstr_fd(" rrb: ", 2);
	putnbr_fd(ops->rrb, 2);
	putstr_fd(" rrr: ", 2);
	putnbr_fd(ops->rrr, 2);
	write(2, "\n", 1);
}

void	print_bench(t_conf conf, double disorder, t_ops *ops)
{
	if (!conf.bench)
		return ;
	putstr_fd("[bench] disorder: ", 2);
	print_percentage(disorder);
	print_strategy(conf, disorder);
	print_ops_part1(ops);
	print_ops_part2(ops);
}
