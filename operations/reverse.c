/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:38:04 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/04 18:52:19 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	reverse(t_stack *s)
{
	t_node	*last;
	t_node	*before_last;

	if (s->size < 2)
		return (0);
	before_last = s->top;
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	last->next = s->top;
	before_last->next = NULL;
	s->top = last;
	return (1);
}

void	rra(t_stack *a)
{
	if (!reverse(a))
		return ;
	write(1, "rra\n", 4);
}

void	rrb(t_stack *b)
{
	if (!reverse(b))
		return ;
	write(1, "rrb\n", 4);
}

void	rrr(t_stack *a, t_stack *b)
{
	if (!reverse(a) || !reverse(b))
		return ;
	write(1, "rrr\n", 4);
}
