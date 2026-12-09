/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_chunk_based.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:39:57 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/09 18:40:52 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

static void find_pos(t_node *t, int *top_rank, int *pos, t_stack *b)
{
    *top_rank = b->size - 1;
    *pos = 0;
    t = b->top;
    while (t && t->rank != *top_rank)
    {
        (*pos)++;
        t = t->next;
    }
}
static void phase_2(t_stack *a, t_stack *b, t_count_operations *count_operations)
{
    int top_rank;
    int pos;
    t_node *t;

    t = b->top;
    find_pos(t, &top_rank, &pos, b);
    while (b->size > 0)
    {
        if (b->top->rank == top_rank)
        {
            pa(a, b, count_operations);
            find_pos(t, &top_rank, &pos, b);
        }
        else
        {
            if (pos > b->size / 2)
                rrb(b, count_operations);
            else
                rb(b, count_operations);
        }
    }
}

void medium_chunk_based(t_stack *a, t_stack *b, t_count_operations *count_operations)
{
    int limit;
    t_node *t;
    int chunk_size;

    if (algorithm_checker(a))
        return;
    chunk_size = ft_calculate_sqrt(a->size);
    limit = chunk_size;
    while (a->size > 0)
    {
        t = a->top;
        if (t->rank < limit)
            pb(a, b, count_operations);
        else
            ra(a, count_operations);
        if (t->rank < limit - chunk_size / 2)
            rb(b, count_operations);
        if (b->size >= limit)
            limit += chunk_size;
    }
    phase_2(a, b, count_operations);
}
