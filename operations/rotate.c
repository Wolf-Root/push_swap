/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 09:55:12 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/09 18:43:16 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int rotate(t_stack *s)
{
	t_node *last;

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

void	ra(t_stack *a, t_count_operations *count_operations)
{
	if (!rotate(a))
		return ;
	if (count_operations->bench == 1)
	{ 
		count_operations->ra++;
		count_operations->total++;
	}
	else
		write(1, "ra\n", 3);
}

void	rb(t_stack *b, t_count_operations *count_operations)
{
	if (!rotate(b))
		return ;
	if (count_operations->bench == 1)
	{ 
		count_operations->rb++;
		count_operations->total++;
	}
	else
		write(1, "rb\n", 3);
}

void	rr(t_stack *a, t_stack *b, t_count_operations *count_operations)
{
	if (!rotate(a) || !rotate(b))
		return ;
	if (count_operations->bench == 1)
	{ 
		count_operations->rr++;
		count_operations->total++;
	}
	else
		write(1, "rr\n", 3);
}
