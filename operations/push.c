/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:25:55 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/14 22:31:04 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	push(t_stack *src, t_stack *des)
{
	t_node	*src_head;

	src_head = src->top;
	src->top = src->top->next;
	src_head->next = des->top;
	des->top = src_head;
	src->size -= 1;
	des->size += 1;
}

void	pa(t_stack *a, t_stack *b, t_ops_count *count_operations)
{
	if (b->size < 1)
		return ;
	push(b, a);
	if (count_operations)
	{
		write(1, "pa\n", 3);
		count_operations->pa++;
		count_operations->total++;
	}
}

void	pb(t_stack *a, t_stack *b, t_ops_count *count_operations)
{
	if (a->size < 1)
		return ;
	push(a, b);
	if (count_operations)
	{
		write(1, "pb\n", 3);
		count_operations->pb++;
		count_operations->total++;
	}
}
