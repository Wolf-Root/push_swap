/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:13:15 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/07 10:45:36 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

// Include the headers.
# include <unistd.h> // For `read` and `write`.
# include <stdlib.h> // For `malloc`, `free` and `exit`.
# include <stddef.h> // For size_t.
# include <limits.h>	// For INT_MIN, INT_MAX
# include "../utils/ft_printf/ft_printf.h"
# include "../utils/libft/libft.h"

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

typedef void (*ptr_func_algo)(t_stack *a, t_stack *b);

typedef struct s_algo_selection 
{
	const char *flag;
	ptr_func_algo selection;
}	t_algorithm;

// Functions prototypes:
int		ft_strcmp(const char *s1, const char *s2);
int		parse_int(const char *s, int *value);
int		parse_args(int argc, char **argv, t_strategy *strategy, t_stack *a);
t_node	*node_new(int value);
int		stack_add_back(t_stack *s, int value);
int		is_in_stack(t_stack *s, int value);
void	stack_free(t_stack *s);
double ft_disorder_calculation(t_stack a);
void ft_ranking(t_stack *a, int (*f)(int a, int b));
int ft_compare_ints(int a, int b);
void ft_print_in_percentage(double disorder);
int ft_calculate_sqrt(int size);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
int algorithm_checker(t_stack *a);
void algorithm_selection(t_strategy *t, t_stack *a, t_stack *b);
void complex_algorithm(t_stack *a, t_stack *b);
void simple_algorithm(t_stack *a, t_stack *b);
void medium_chunk_based(t_stack *a, t_stack *b);
void adaptive_algorithm(t_stack *a, t_stack *b);

















// Disorder && Rank
double	ft_disorder_calculation(t_stack a);
void	ft_print_in_percentage(double disorder);
void	ft_ranking(t_stack *a);

#endif
