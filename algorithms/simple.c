/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:55:08 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/10 15:12:00 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	min_num_index(t_stack *a)
{
	int		min;
	int		index;
	int		i;
	t_node	*tmp;

	tmp = a->top;
	min = tmp->value;
	index = 0;
	i = 0;
	while (tmp)
	{
		if (min > tmp->value)
		{
			min = tmp->value;
			index = i;
		}
		tmp = tmp->next;
		i++;
	}
	return (index);
}

static void	push_min_to_top(t_stack *a, int index, t_ops_count *ops_count)
{
	while (index > 0 && index <= a->size / 2)
	{
		ra(a, ops_count);
		index--;
	}
	while (index > a->size / 2 && index < a->size)
	{
		rra(a, ops_count);
		index++;
	}
}

static void	selection_sort(t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	while (a->size > 3)
	{
		push_min_to_top(a, min_num_index(a), ops_count);
		pb(a, b, ops_count);
	}
	sort_three(a, ops_count);
	while (b->size > 0)
		pa(a, b, ops_count);
}

void	simple(t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	if (a->size < 2)
		return ;
	else if (a->size == 2)
		sa(a, ops_count);
	else if (a->size == 3)
		sort_three(a, ops_count);
	else
		selection_sort(a, b, ops_count);
}
