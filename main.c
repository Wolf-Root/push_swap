/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/11/28 21:13:43 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

int main(int argc, char **argv)
{
    t_strategy *strategy;
    t_stack *a;
    t_stack *b;

    if (argc < 2)
        return (0);
    strategy->strategy = "--adaptive";
    strategy->bench = 0;
    a->top = NULL;
    a->size = 0;
    b->top = NULL;
    b->size = 0;

    if (!parse_args(argc, argv, &strategy, &a))
    {
        write(1, "Error\n", 6);
        return (1);
    }
    if (a->size = 0)
        return (0);
    stack_free(&a);
    stack_free(&b);
    return (0);
}