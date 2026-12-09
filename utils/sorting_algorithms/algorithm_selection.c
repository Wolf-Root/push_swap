/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_selection.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:38:12 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/09 18:38:13 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

void initilizing_algorithms(t_algorithm *arr)
{
    arr[0] = (t_algorithm){"--simple", simple_algorithm};
    arr[1] = (t_algorithm){"--complex", complex_algorithm};
    arr[2] = (t_algorithm){"--medium", medium_chunk_based};
    arr[3] = (t_algorithm){"--adaptive", adaptive_algorithm};
}

void algorithm_selection(t_strategy *t, t_stack *a, t_stack *b, t_count_operations *count_operations)
{
    int i;
    t_algorithm arr[4];

    initilizing_algorithms(arr);
    if (t->is_there_strategy == 0)
        arr[3].selection(a, b, count_operations);
    i = 0;
    while (i < 4)
    {
        if (!ft_strcmp(t->strategy, arr[i].flag))
        {
            arr[i].selection(a, b, count_operations);
            return;
        }
        i++;
    }
}

