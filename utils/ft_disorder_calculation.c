/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_disorder_calculation.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:29:49 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/03 18:42:26 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void ft_writer(int n, int fd)
{
    int remainder;
    int division;

    division = n / 100;
    remainder = n % 100;
    ft_putnbr_fd(division, fd);
    ft_putchar_fd('.', fd);
    if (remainder < 10)
        ft_putchar_fd('0', fd);
    ft_putnbr_fd(remainder, fd);
    ft_putchar_fd('%', fd);
}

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
void ft_print_in_percentage(double disorder)
{
    ft_writer((int)((disorder * 10000) + 0.5), 2);
}