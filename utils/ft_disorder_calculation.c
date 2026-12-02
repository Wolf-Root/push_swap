#include "../includes/push_swap.h"

double ft_disorder_calculation(t_stack a)
{
    t_node *i; 
    t_node *j;
    int total_pairs;
    int mistakes;

    total_pairs = 0;
    mistakes = 0;
    i = a.top; // i points to the first node
    j = i->next; // j points to the next node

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
