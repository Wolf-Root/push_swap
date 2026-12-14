/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:38:04 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/14 10:41:40 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	reverse(t_stack *s)
{
	t_node	*before_last;

	if (s->size < 2)
		return (0);
	before_last = s->top;
	while (before_last->next->next)
		before_last = before_last->next;
	before_last->next->next = s->top;
	s->top = before_last->next;
	before_last->next = NULL;
	return (1);
}

void	rra(t_stack *a, t_ops_count *count_operations)
{
	if (!reverse(a))
		return ;
	write(1, "rra\n", 4);
	if (count_operations)
	{
		count_operations->rra++;
		count_operations->total++;
	}
}

void	rrb(t_stack *b, t_ops_count *count_operations)
{
	if (!reverse(b))
		return ;
	write(1, "rrb\n", 4);
	if (count_operations)
	{
		count_operations->rrb++;
		count_operations->total++;
	}
}

void	rrr(t_stack *a, t_stack *b, t_ops_count *count_operations)
{
	if (!reverse(a) || !reverse(b))
		return ;
	write(1, "rrr\n", 4);
	if (count_operations)
	{
		count_operations->rrr++;
		count_operations->total++;
	}
}
