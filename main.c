/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/10 15:12:39 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

static void print_stack(t_stack *s, char name)
{
	t_node *tmp = s->top;

	ft_printf("Stack %c size == %d\n", name, s->size);

	ft_printf("Stack %c = [ ", name);
	while (tmp)
	{
		ft_printf("%d ", tmp->value);
		if (tmp->next)
			ft_printf("-> ");
		tmp = tmp->next;
	}
	ft_printf("]\n");
}

static void	initialize(t_stack *a, t_stack *b, t_strategy *strategy, double *disorder, t_ops_count *op_cou)
{
	disorder = 0;
	a->size = 0;
	a->top = NULL;
	b->size = 0;
	b->top = NULL;
	strategy->strategy = "--adaptive";
	strategy->bench = 0;
	strategy->is_there_strategy = 0;
	ft_bzero(op_cou, sizeof(t_ops_count));
}

static void ft_bench(double disorder, t_strategy strategy, t_ops_count *ops_count)
{
	ft_printf("[bench] Disorder =  %f%%\n", disorder);
	ft_printf("[bench] strategy:  %s / O(%s)\n", strategy.strategy);
	ft_printf("[bench] total_ops:  %d\n", ops_count->total);
	ft_printf("[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n", ops_count->sa, ops_count->sb, ops_count->ss, ops_count->pa, ops_count->pb);
	ft_printf("[bench] ra:  %d  rb:  %d  rr:  %d  rra:  %d  rrb:  %d  rrr:  %d\n", ops_count->ra, ops_count->rb, ops_count->rr, ops_count->rra, ops_count->rrb, ops_count->rrr);
}

int main(int argc, char **argv)
{
	t_strategy	strategy;
	t_stack		a;
	t_stack		b;
	t_ops_count ops_count;
	double		disorder;

	if (argc < 2)
		return (0);
	initialize(&a, &b, &strategy, &disorder, &ops_count);
	if (!parse_args(argc, argv, &strategy, &a))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (a.size >= 2)
		disorder = ft_disorder_calculation(a);
	if (is_sorted(a))
		return (0);
	ft_ranking(&a);
	if (strategy.bench)
	{ 
		ops_count.bench = 1;
		algorithm_selection(strategy, &a, &b, &ops_count);
		ft_bench(disorder, strategy, &ops_count);
	}
	else 
		algorithm_selection(strategy, &a, &b, &ops_count);
	
	
	print_stack(&a, 'A');

	if (a.size == 0)
		return (0);
	stack_free(&a);
	stack_free(&b);
	return (0);
}
