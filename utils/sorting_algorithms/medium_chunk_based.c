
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
static void phase_2(t_stack *a, t_stack *b)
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
            pa(a, b);
            find_pos(t, &top_rank, &pos, b);
        } else {
            if (pos > b->size / 2)
                rrb(b);
            else
                rb(b);
        }
    }
}

void medium_chunk_based(t_stack *a, t_stack *b)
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
            pb(a, b);
        else
            ra(a);
        if (t->rank < limit - chunk_size / 2)
            rb(b);
        if (b->size >= limit)
            limit += chunk_size;
    }
    phase_2(a, b);
}
