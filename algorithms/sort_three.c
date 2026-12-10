/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:54:02 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/10 14:37:27 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	sort_three(t_stack *a, t_ops_count *ops_count)
{
	t_node	*tmp;

	tmp = a->top;
	while (tmp && !is_sorted(*a))
	{
		if (a->top->value > a->top->next->value)
			sa(a, ops_count);
		else
			rra(a, ops_count);
		tmp = tmp->next;
	}
}
