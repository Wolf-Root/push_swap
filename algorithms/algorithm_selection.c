/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_selection.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:38:12 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/09 18:38:13 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void algorithm_selection(t_strategy strategy, t_stack *a, t_stack *b, t_ops_count *count_operations)
{
	if (ft_strcmp(strategy.strategy, "simple"))
		simple(a, b, count_operations);
	if (ft_strcmp(strategy.strategy, "medium"))
		medium_chunk_based(a, b, count_operations);
	if (ft_strcmp(strategy.strategy, "complex"))
		complex_algorithm(a, b, count_operations);
	if (ft_strcmp(strategy.strategy, "adaptive"))
		adaptive_algorithm(a, b, count_operations);
}
