/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_selection.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:38:12 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/12 17:00:32 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	algorithm_selection(t_strategy strategy, t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	double	disorder;

	disorder = ft_disorder_calculation(*a);
	if (!ft_strcmp(strategy.strategy, "--simple"))
		simple(a, b, ops_count);
	else if (!ft_strcmp(strategy.strategy, "--medium"))
		medium_chunk_based(a, b, ops_count);
	else if (!ft_strcmp(strategy.strategy, "--complex"))
		complex_algorithm(a, b, ops_count);
	else
		adaptive_algorithm(a, b, ops_count, disorder);

	if (strategy.bench)
		bench(disorder, strategy, *ops_count);
}
