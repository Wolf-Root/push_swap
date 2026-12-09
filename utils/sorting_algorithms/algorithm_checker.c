/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_checker.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:39:45 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/09 18:41:51 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

int algorithm_checker(t_stack *a)
{
    t_node *i;
    t_node *j;

    i = a->top;
    j = i->next;

    while (i && j)
    {
        if (i->value > j->value)
            return (0);
        i = i->next;
        j = i->next;
    }
    return (1);
}
