/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ranking.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 21:00:25 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/05 18:16:28 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int  ft_compare_ints(int a, int b)
{
    if (a < b)
        return (1);
    return (0);
}

void ft_ranking(t_stack *a)
{
    t_node *head;
    t_node *j;
    t_node *i;

    if (!a)
        return;
    head = a->top;
    i = head;
    j = i;
    while (i)
    {
        i->rank = 0;
        while (j)
        {
            if (ft_compare_ints(j->value, i->value))
                i->rank++;
            j = j->next;
        }
        i = i->next;
        j = head;
    }
}
