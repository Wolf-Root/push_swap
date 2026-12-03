/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ranking.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 21:00:25 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/03 22:01:54 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

int ft_compare_ints(int a, int b)
{
    if (a < b)
        return (1);
    return (0);
}

void ft_ranking(t_stack *a, int (*f)(int a, int b))
{
    t_node *head;
    t_node *j;
    t_node *i;

    if (!a || !f)
        return;
    head = a->top;
    i = head;
    j = i;
    while (i)
    {
        i->rank = 0;
        while (j)
        {
            if (f(j->value, i->value))
                i->rank++;
            j = j->next;
        }
        i = i->next;
        j = head;
    }
}
/*
void ft_print_rank(t_stack a)
{
    t_node *node;

    node = a.top;

    while (node)
    {
        ft_putnbr_fd(node->value, 1);
        ft_putchar_fd('\n', 1);
        ft_putnbr_fd(node->rank, 1);
        ft_putchar_fd('\n', 1);
        node = node->next;
    }
}
*/
