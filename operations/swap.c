/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 10:52:49 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/14 22:31:17 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	swap(t_stack *s)
{
	t_node	*one;
	t_node	*two;

	if (s->size < 2)
		return (0);
	one = s->top;
	two = one->next;
	one->next = two->next;
	two->next = one;
	s->top = two;
	return (1);
}

void	sa(t_stack *a, t_ops_count *count_operations)
{
	if (!swap(a))
		return ;
	if (count_operations)
	{
		write(1, "sa\n", 3);
		count_operations->sa++;
		count_operations->total++;
	}
}

void	sb(t_stack *b, t_ops_count *count_operations)
{
	if (!swap(b))
		return ;
	if (count_operations)
	{
		write(1, "sb\n", 3);
		count_operations->sb++;
		count_operations->total++;
	}
}

void	ss(t_stack *a, t_stack *b, t_ops_count *count_operations)
{
	if (!swap(a) || !swap(b))
		return ;
	if (count_operations)
	{
		write(1, "ss\n", 3);
		count_operations->ss++;
		count_operations->total++;
	}
}
