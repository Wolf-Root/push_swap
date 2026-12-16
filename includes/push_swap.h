/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:13:15 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/16 17:05:45 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

// Include the headers.
# include <unistd.h>
# include <stdlib.h>
# include <stddef.h>
# include <limits.h>

# include "ft_printf.h"
# include "libft.h"	

// Types
typedef unsigned int	t_bool;

typedef struct s_strategy
{
	const char	*strategy;
	t_bool		is_there_strategy;
	t_bool		bench;
}	t_strategy;

typedef struct s_node
{
	int				value;
	int				rank;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_stack;

typedef struct s_ops_count
{
	size_t	pa;
	size_t	pb;
	size_t	rra;
	size_t	rrb;
	size_t	rrr;
	size_t	ra;
	size_t	rb;
	size_t	rr;
	size_t	sa;
	size_t	sb;
	size_t	ss;
	size_t	total;
}	t_ops_count;

// Functions prototypes:
int		parse_int(const char *s, int *value);
int		parse_args(int argc, char **argv, t_strategy *strategy, t_stack *a);
t_node	*node_new(int value);
int		stack_add_back(t_stack *s, int value);
int		is_in_stack(t_stack *s, int value);
void	free_stacks(t_stack *a, t_stack *b);
double	ft_disorder_calculation(t_stack a);
void	ft_ranking(t_stack *a);
int		ft_calculate_sqrt(int size);
int		is_sorted(t_stack s);
void	bench(double disorder, t_strategy strategy, t_ops_count ops_count);
void	ft_initialize(t_stack *a, t_stack *b,
			t_strategy *strategy, t_ops_count *ops_count);

// Operations:
void	pa(t_stack *a, t_stack *b, t_ops_count *ops_count);
void	pb(t_stack *a, t_stack *b, t_ops_count *ops_count);
void	rra(t_stack *a, t_ops_count *ops_count);
void	rrb(t_stack *b, t_ops_count *ops_count);
void	rrr(t_stack *a, t_stack *b, t_ops_count *ops_count);
void	ra(t_stack *a, t_ops_count *ops_count);
void	rb(t_stack *b, t_ops_count *ops_count);
void	rr(t_stack *a, t_stack *b, t_ops_count *ops_count);
void	sa(t_stack *a, t_ops_count *ops_count);
void	sb(t_stack *b, t_ops_count *ops_count);
void	ss(t_stack *a, t_stack *b, t_ops_count *ops_count);

// Algorithms:
void	sort_three(t_stack *a, t_ops_count *ops_count);
void	sort_under_six(t_stack *a, t_stack *b, t_ops_count *ops_count);
void	selection_sort(t_stack *a, t_stack *b, t_ops_count *ops_count);
void	simple(t_stack *a, t_stack *b, t_ops_count *ops_count);
int		algorithm_checker(t_stack *a);
void	algorithm_selection(t_strategy strategy, t_stack *a,
			t_stack *b, t_ops_count *ops_count);
void	complex_algorithm(t_stack *a, t_stack *b, t_ops_count *ops_count);
void	medium_chunk_based(t_stack *a, t_stack *b, t_ops_count *ops_count);
void	adaptive_algorithm(t_stack *a, t_stack *b,
			t_ops_count *ops_count, double disorder);

#endif
