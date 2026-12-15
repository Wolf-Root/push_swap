/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/15 18:48:12 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

static int	success(t_stack *a, t_stack *b,
	t_strategy strategy, t_ops_count *ops_count)
{
	if (a->size < 2 || is_sorted(*a))
	{
		free_stacks(a, b);
		return (0);
	}
	ft_ranking(a);
	algorithm_selection(strategy, a, b, ops_count);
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
	ft_initialize(&a, &b, &strategy, &ops_count);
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
	free_stacks(&a, &b);
	return (0);
}
