/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_chunk_based.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:39:57 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/10 16:29:14 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	find_pos(t_node *t, int *top_rank, int *pos, t_stack *b)
{
	*top_rank = b->size - 1;
	*pos = 0;
	t = b->top;
	while (t && t->rank != *top_rank)
	{
		(*pos)++;
		t = t->next;
	}
}

static void	phase_2(t_stack *a, t_stack *b, t_ops_count *count_operations)
{
	int		top_rank;
	int		pos;
	t_node	*t;

	t = b->top;
	find_pos(t, &top_rank, &pos, b);
	while (b->size > 0)
	{
		if (b->top->rank == top_rank)
		{
			pa(a, b, count_operations);
			find_pos(t, &top_rank, &pos, b);
		}
		else
		{
			if (pos > b->size / 2)
				rrb(b, count_operations);
			else
				rb(b, count_operations);
		}
	}
}

static void phase_1(t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	int		limit;
	int		chunk_size;
	t_node	*t;
	
	chunk_size = ft_calculate_sqrt(a->size);
	limit = chunk_size;
	while (a->size > 0)
		{
			t = a->top;
			if (t->rank < limit)
				pb(a, b, ops_count);
			else
				ra(a, ops_count);
			if (t->rank < limit - chunk_size / 2)
				rb(b, ops_count);
			if (b->size >= limit)
				limit += chunk_size;
		}
}

void	medium_chunk_based(t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	if (a->size < 2)
		return ;
	else if (a->size == 2)
		sa(a, ops_count);
	else if (a->size == 3)
		sort_three(a, ops_count);
	else
	{ 
		phase_1(a, b, ops_count);
		phase_2(a, b, ops_count);
	}
}
