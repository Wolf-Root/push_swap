/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:02:21 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/12 11:50:03 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

t_node	*node_new(int value)
{
	t_node	*node;

	node = (t_node *) malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = value;
	node->rank = -1;
	node->next = NULL;
	return (node);
}

int	stack_add_back(t_stack *s, int value)
{
	t_node	*node;
	t_node	*current;

	node = node_new(value);
	if (!node)
		return (0);
	if (!s->top)
		s->top = node;
	else
	{
		current = s->top;
		while (current->next)
			current = current->next;
		current->next = node;
	}
	s->size++;
	return (1);
}

int	is_in_stack(t_stack *s, int value)
{
	t_node	*current;

	current = s->top;
	while (current)
	{
		if (current->value == value)
			return (1);
		current = current->next;
	}
	return (0);
}

void	free_stacks(t_stack *a, t_stack *b)
{
	t_node	*tmp;

	while (a->top)
	{
		tmp = a->top->next;
		free(a->top);
		a->top = tmp;
	}
	while (b->top)
	{
		tmp = b->top->next;
		free(b->top);
		b->top = tmp;
	}
	a->size = 0;
	b->size = 0;
}
