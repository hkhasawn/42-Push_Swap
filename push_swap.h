/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hkhasawn <hkhasawn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 14:53:57 by hkhasawn          #+#    #+#             */
/*   Updated: 2026/03/03 00:58:16 by hkhasawn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>

/* ============================ STRUCTS ============================ */

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}					t_node;

typedef struct s_stack
{
	t_node			*top;
	t_node			*tail;
	int				size;
}					t_stack;

typedef enum e_strategy
{
	Simple,
	Medium,
	Complex,
	Adaptive
}					t_strategy;

typedef struct s_conf
{
	t_strategy		strategy;
	int				bench;
	int				start;
}					t_conf;

typedef struct s_op
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	int				total;
}					t_ops;

/* ============================ UTILS ============================ */

int					ft_strcmp(char *s1, char *s2);
int					ft_atoi(char *str);
int					is_valid_number(char *str);
char				**ft_split(char *s);

/* ============================ ERROR ============================ */

void				printerror(void);

/* ============================ STACK CORE ============================ */

void				init_stack(t_stack *stack);
t_node				*new_node(int value);
void				add_back(t_stack *stack, t_node *node);
void				free_stack(t_stack *stack);

/* ============================ LOW LEVEL OPS ============================ */

void				swap_stack(t_stack *stack);
void				push_stack(t_stack *from, t_stack *to);
void				rotate_stack(t_stack *stack);
void				rrotate_stack(t_stack *stack);

/* ============================ WRAPPER OPS ============================ */

void				sa(t_stack *a, t_ops *ops);
void				sb(t_stack *b, t_ops *ops);
void				ss(t_stack *a, t_stack *b, t_ops *ops);

void				pa(t_stack *a, t_stack *b, t_ops *ops);
void				pb(t_stack *a, t_stack *b, t_ops *ops);

void				ra(t_stack *a, t_ops *ops);
void				rb(t_stack *b, t_ops *ops);
void				rr(t_stack *a, t_stack *b, t_ops *ops);

void				rra(t_stack *a, t_ops *ops);
void				rrb(t_stack *b, t_ops *ops);
void				rrr(t_stack *a, t_stack *b, t_ops *ops);

/* ============================ PARSING ============================ */

t_conf				read_flag(int ac, char **av);
void				parse_numbers(t_stack *a, int ac, char **av, int start);
void				check_duplicates(t_stack *a);
int					is_sorted(t_stack *a);

/* ============================ INDEXING ============================ */

void				assign_index(t_stack *a);

/* ============================ STRATEGIES ============================ */

int					find_min(t_stack *a);
void				simple_sort(t_stack *a, t_stack *b, t_ops *ops);
void				medium_sort(t_stack *a, t_stack *b, t_ops *ops);

/* ============================ METRICS ============================ */

double				compute_disorder(t_stack *a);
void				print_bench(t_conf conf, double disorder, t_ops *ops);
void				putstr_fd(char *s, int fd);
void				putnbr_fd(int n, int fd);
void				complex_sort(t_stack *a, t_stack *b, t_ops *ops);
void				adaptive_sort(t_stack *a, t_stack *b, double disorder,
						t_ops *ops);
#endif
