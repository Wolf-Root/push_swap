/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:55:12 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/14 10:40:18 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	rotate(t_stack *s)
{
	t_node	*last;

	if (s->size < 2)
		return (0);
	last = s->top;
	while (last->next)
		last = last->next;
	last->next = s->top;
	s->top = s->top->next;
	last->next->next = NULL;
	return (1);
}

void	ra(t_stack *a, t_ops_count *count_operations)
{
	if (!rotate(a))
		return ;
	write(1, "ra\n", 3);
	if (count_operations)
	{
		count_operations->ra++;
		count_operations->total++;
	}
}

void	rb(t_stack *b, t_ops_count *count_operations)
{
	if (!rotate(b))
		return ;
	write(1, "rb\n", 3);
	if (count_operations)
	{
		count_operations->rb++;
		count_operations->total++;
	}
}

void	rr(t_stack *a, t_stack *b, t_ops_count *count_operations)
{
	if (!rotate(a) || !rotate(b))
		return ;
	write(1, "rr\n", 3);
	if (count_operations)
	{
		count_operations->rr++;
		count_operations->total++;
	}
}
