/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_initialize.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 22:09:48 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/14 22:26:48 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	ft_initialize(t_stack *a, t_stack *b,
	t_strategy *strategy, t_ops_count *ops_count)
{
	a->size = 0;
	a->top = NULL;
	b->size = 0;
	b->top = NULL;
	if (strategy)
	{
		strategy->strategy = "--adaptive";
		strategy->bench = 0;
		strategy->is_there_strategy = 0;
	}
	if (ops_count)
		ft_bzero(ops_count, sizeof(t_ops_count));
}
