/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:55:08 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/09 20:57:38 by yaboualk         ###   ########.fr       */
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

static void	push_min_to_top(t_stack *a, int index)
{
	while (index > 0 && index <= a->size / 2)
	{
		ra(a);
		index--;
	}
	while (index > a->size / 2 && index < a->size)
	{
		rra(a);
		index++;
	}
}

static void	selection_sort(t_stack *a, t_stack *b)
{
	while (a->size > 3)
	{
		push_min_to_top(a, min_num_index(a));
		pb(a, b);
	}
	sort_three(a);
	while (b->size > 0)
		pa(a, b);
}

void	simple(t_stack *a, t_stack *b)
{
	if (is_sorted(*a) || a->size < 2)
		return ;
	else if (a->size == 2)
		sa(a);
	else if (a->size == 3)
		sort_three(a);
	else
		selection_sort(a, b);
}
