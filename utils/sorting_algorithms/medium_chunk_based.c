
#include "../../includes/push_swap.h"

static void move_to_a(t_stack *a, t_stack *b)
{
    while (b->size > 0)
        pa(a, b);
}

void medium_chunk_based(t_stack *a, t_stack *b)
{
    int limit;
    int chunk_size;

    chunk_size = ft_calculate_sqrt(a->size);
    limit = chunk_size;
    while (a->size > 0)
    {
        if (a->top->rank < limit)
            pb(a, b);
        else
            ra(a);
        if (a->top->rank < limit - chunk_size / 2)
            rb(b);
        if (b->size >= limit)
            limit += chunk_size;
    }
    move_to_a(a , b);
}
