/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/06 14:44:49 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"
#include "utils/ft_printf/ft_printf.h"
#include <stdio.h>

static void print_stack(t_stack *s, char name)
{
	t_node *tmp = s->top;
	int i = 0;
	
	printf("Stack %c size == %d\n",name, s->size);

	while (tmp)
	{
		printf("Stack %c[%d] %d Rank = %d\n", name, i++, tmp->value, tmp->rank);
		tmp = tmp->next;
	}
}

int main(int argc, char **argv)
{
	t_strategy strategy = {"--adaptive", 0, 0};
	t_stack a = {NULL, 0};
	t_stack b = {NULL, 0};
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
	
	printf("strategy == %s\n", strategy.strategy);

	if (strategy.bench)
	{
		ft_printf("Disorder = %f%%\n", disorder);
		printf("\nbenchmark mode enabled\n");
	}
	
	ft_ranking(&a);
	print_stack(&a, 'A');
	
	if (a.size == 0)
		return (0);
	stack_free(&a);
	stack_free(&b);
	return (0);
}
