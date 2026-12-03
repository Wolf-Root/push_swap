/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 10:52:49 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/03 16:23:11 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	swap(t_stack *s)
{
	t_node	*one;
	t_node	*two;

	if (!s || !s->top || !s->top->next)
		return (0);
	one = s->top;
	two = one->next;
	one->next = two->next;
	two->next = one;
	s->top = two;
	return (1);
}

void	sa(t_stack *a)
{
	if (!swap(a))
		return ;
	write(1, "sa", 2);
	write(1, "\n", 1);
}

void	sb(t_stack *b)
{
	if (!swap(b))
		return ;
	write(1, "sb", 2);
	write(1, "\n", 1);
}

void	ss(t_stack *a, t_stack *b)
{
	if (!swap(a) || !swap(b))
		return ;
	write(1, "ss", 2);
	write(1, "\n", 1);
}
