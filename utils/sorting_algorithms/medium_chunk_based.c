
#include "../../includes/push_swap.h"

static void move_to_a(t_stack *a, t_stack *b)
{
    while (b->size > 0)
        pa(a, b);
}

void medium_chunk_based(t_stack *a, t_stack *b)
{
    t_node *i;
    int limit;
    int chunk_size;

    i = a->top;
    chunk_size = ft_calculate_sqrt(a->size);
    limit = chunk_size;
    while (a->size > 0)
    {
        if (i->rank < limit)
            pb(a, b);
        else
            ra(a);
        if (i->rank < limit - chunk_size / 2)
            rb(b);
        if (b->size >= limit)
            limit += chunk_size;
        i = a->top;
    }
    move_to_a(a , b);
}
