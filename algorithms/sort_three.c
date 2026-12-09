/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:54:02 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/09 20:57:48 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	sort_three(t_stack *a)
{
	t_node	*tmp;

	tmp = a->top;
	while (tmp && !is_sorted(*a))
	{
		if (a->top->value > a->top->next->value)
			sa(a);
		else
			rra(a);
		tmp = tmp->next;
	}
}
