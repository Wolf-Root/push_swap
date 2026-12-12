/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/12 16:28:52 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

static void	print_stack(t_stack *s, char name)
{
	t_node	*tmp;

	tmp = s->top;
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

static void	initialize(t_stack *a, t_stack *b,
						t_strategy *strategy, t_ops_count *op_cou)
{
	a->size = 0;
	a->top = NULL;
	b->size = 0;
	b->top = NULL;
	strategy->strategy = "--adaptive";
	strategy->bench = 0;
	strategy->is_there_strategy = 0;
	ft_bzero(op_cou, sizeof(t_ops_count));
}

static int	success(t_stack *a, t_stack *b,
						t_strategy strategy, t_ops_count *ops_count)
{
	double	disorder;

	if (a->size < 2 || is_sorted(*a))
	{
		free_stacks(a, b);
		return (0);
	}
	disorder = ft_disorder_calculation(*a);
	ft_ranking(a);
	algorithm_selection(strategy, a, b, ops_count);
	if (strategy.bench)
		bench(disorder, strategy, *ops_count);
	return (1);
}

int	main(int argc, char **argv)
{
	t_strategy	strategy;
	t_stack		a;
	t_stack		b;
	t_ops_count	ops_count;

	if (argc < 2)
		return (0);
	initialize(&a, &b, &strategy, &ops_count);
	if (parse_args(argc, argv, &strategy, &a))
	{
		if (!success(&a, &b, strategy, &ops_count))
			return (0);
	}
	else
	{
		ft_printf("Error\n");
		free_stacks(&a, &b);
		return (1);
	}
	print_stack(&a, 'A');
	free_stacks(&a, &b);
	return (0);
}
