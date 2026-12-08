/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/03 22:02:00 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"
#include <stdio.h>

int main(int argc, char **argv)
{
	t_strategy strategy;
	t_stack a;
	t_stack b;
	double disorder;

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
	ft_ranking(&a, ft_compare_ints);
	// ft_print_rank(a);
	t_node *tmp = a.top;
	int i = 0;

	while (tmp)
	{
		printf("stack[%d] = %d\n", i, tmp->value);
		tmp = tmp->next;
		i++;
	}
	// printf("the disorder value is : %.2f\n", disorder);
	
	algorithm_selection(&strategy, &a, &b);
	//if (!algorithm_checker(&a))
	//{
		ft_putstr_fd("A", 1);
		tmp = a.top;
		i = 0;

		while (tmp)
		{
			printf("stack[%d] = %d\n", i, tmp->value);
			tmp = tmp->next;
			i++;
		}
	//}


	if (a.size == 0)
		return (0);
	stack_free(&a);
	stack_free(&b);
	return (0);
}
