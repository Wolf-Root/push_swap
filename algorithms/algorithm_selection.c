/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_selection.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:38:12 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/10 21:36:29 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	algorithm_selection(t_strategy strategy, t_stack *a, t_stack *b,
							t_ops_count *ops_count)
{
	if (!ft_strcmp(strategy.strategy, "--simple"))
		simple(a, b, ops_count);
	if (!ft_strcmp(strategy.strategy, "--medium"))
		medium_chunk_based(a, b, ops_count);
	if (!ft_strcmp(strategy.strategy, "--complex"))
		complex_algorithm(a, b, ops_count);
	if (!ft_strcmp(strategy.strategy, "--adaptive"))
		adaptive_algorithm(a, b, ops_count);
}
