/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_disorder_calculation.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:29:49 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/06 14:42:04 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

double ft_disorder_calculation(t_stack a)
{
    t_node *i;
    t_node *j;
    int total_pairs;
    int mistakes;

    total_pairs = 0;
    mistakes = 0;
    i = a.top;
    j = i->next;

    while (i)
    {
        while (j)
        {
            total_pairs++;
            if (i->value > j->value)
                mistakes++;
            j = j->next;
        }
        i = i->next;
        if (!i)
            break;
        j = i->next;
    }
    return ((double)mistakes / total_pairs);
}
