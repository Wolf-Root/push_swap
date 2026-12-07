
#include "../../includes/push_swap.h"

static void move_to_a(t_stack *a, t_stack *b)
{
    while (b->size > 0)
        pa(a, b);
}
static int check_algorithm(t_stack *a)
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
