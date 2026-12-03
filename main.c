/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/01 15:13:52 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_strategy	strategy;
	t_stack		a;
	t_stack		b;
	double		disorder;

	disorder = 0;

	if (argc < 2)
		return (0);
	strategy.strategy = "--adaptive";
	strategy.is_there_strategy = 0;
	strategy.bench = 0;
	a.top = NULL;
	a.size = 0;
	b.top = NULL;
	b.size = 0;
	if (!parse_args(argc, argv, &strategy, &a))
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (a.size >= 2) 
		disorder = ft_disorder_calculation(a);
	printf("strategy == %s\n", strategy.strategy);
	if (strategy.bench)
	{ 
		ft_print_in_percentage(disorder);
		write(1, "\n", 1);
		printf("benchmark mode enabled\n");
	}

	
	t_node	*tmp = a.top;
	int i = 0;

	while (tmp)
	{
		printf("stack[%d] = %d\n", i, tmp->value);
		tmp = tmp->next;
		i++;
	}
	printf("the disorder value is : %.2f\n", disorder);
	if (a.size == 0)
		return (0);
	stack_free(&a);
	stack_free(&b);
	return (0);
}
