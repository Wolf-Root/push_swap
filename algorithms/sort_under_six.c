/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_under_six.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:40:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/16 22:47:44 by yaboualk         ###   ########.fr       */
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

void	sort_under_six(t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	if (a->size == 2 && !is_sorted(*a))
		sa(a, ops_count);
	else if (a->size == 3 && !is_sorted(*a))
		sort_three(a, ops_count);
	else
		selection_sort(a, b, ops_count);
}
