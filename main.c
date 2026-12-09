/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/09 18:42:25 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

static void print_stack(t_stack *s, char name)
{
	t_node *tmp = s->top;
	int i = 0;

	ft_printf("Stack %c size == %d\n", name, s->size);

	while (tmp)
	{
		ft_printf("Stack %c[%d] %d Rank = %d\n", name, i++, tmp->value, tmp->rank);
		tmp = tmp->next;
	}
}

static void ft_bench(double disorder, t_strategy strategy, t_count_operations *count_operations)
{
		ft_printf("[bench] Disorder =  %f%%\n", disorder);
		ft_printf("[bench] strategy:  %s / O(%s)\n", strategy.strategy);
		ft_printf("[bench] total_ops:  %d\n", count_operations->total);
		ft_printf("[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n", count_operations->sa, count_operations->sb, count_operations->ss, count_operations->pa, count_operations->pb);
		ft_printf("[bench] ra:  %d  rb:  %d  rr:  %d  rra:  %d  rrb:  %d  rrr:  %d\n", count_operations->ra, count_operations->rb, count_operations->rr, count_operations->rra, count_operations->rrb, count_operations->rrr);
}

int main(int argc, char **argv)
{
	t_strategy strategy = {"--adaptive", 0, 0};
	t_stack a = {NULL, 0};
	t_stack b = {NULL, 0};
	t_count_operations count_operations = {0};

	count_operations.bench = 0;
	double disorder = 0;

	if (argc < 2)
		return (0);
	if (!parse_args(argc, argv, &strategy, &a))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (a.size >= 2)
		disorder = ft_disorder_calculation(a);
		ft_ranking(&a);
	if (strategy.bench)
	{ 
		count_operations.bench = 1;
		algorithm_selection(&strategy, &a, &b, &count_operations);
		ft_bench(disorder, strategy, &count_operations);
	}
	else 
		algorithm_selection(&strategy, &a, &b, &count_operations);
	print_stack(&a, 'A');

	if (a.size == 0)
		return (0);
	stack_free(&a);
	stack_free(&b);
	return (0);
}
