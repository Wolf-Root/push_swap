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