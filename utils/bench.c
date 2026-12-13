/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:52:50 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/12 20:42:00 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	ft_putstrategy(double disorder, const char *strategy)
{
	if (!ft_strcmp(strategy, "--adaptive"))
	{
		if (disorder < 0.2)
			ft_printf("[bench] strategy:  Adaptive / O(n^2)\n");
		else if (disorder >= 0.2 && disorder < 0.5)
			ft_printf("[bench] strategy:  Adaptive /  O(n√n)\n");
		else
			ft_printf("[bench] strategy:  Adaptive / O(n log n)\n");
	}
	else
	{
		if (!ft_strcmp(strategy, "--simple"))
			ft_printf("[bench] strategy:  Simple / O(n^2)\n");
		else if (!ft_strcmp(strategy, "--medium"))
			ft_printf("[bench] strategy:  Medium /O(n√n)\n");
		else
			ft_printf("[bench] strategy:  Complex / O(n log n)\n");
	}
}

void	bench(double disorder, t_strategy strategy, t_ops_count ops_count)
{
	ft_printf("[bench] disorder:  %f%%\n", (disorder * 100));
	ft_putstrategy(disorder, strategy.strategy);
	ft_printf("[bench] total_ops:  %d\n", ops_count.total);
	ft_printf("[bench] sa:  %d  sb:  %d  ", ops_count.sa, ops_count.sb);
	ft_printf("ss:  %d  pa:  %d  ", ops_count.ss, ops_count.pa);
	ft_printf("pb:  %d\n", ops_count.pb);
	ft_printf("[bench] ra:  %d  rb:  %d  ", ops_count.ra, ops_count.rb);
	ft_printf("rr:  %d  rra:  %d  ", ops_count.rr, ops_count.rra);
	ft_printf("rrb:  %d  rrr:  %d\n", ops_count.rrb, ops_count.rrr);
}
