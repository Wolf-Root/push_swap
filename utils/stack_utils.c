#include "includes/push_swap.h"

t_node *node_new(int value)
{
    t_node *node;

    node = malloc(sizeof(t_node));
    if (!node)
        return (NULL);
    node->value = value;
    node->rank = -1;
    node->next = NULL;

    return (node);
}

int stack_add_back(t_stack *s, int value)
{
    t_node *node;
    t_node *current;

    node = node_new(value);
    if (!node)
        return (0);
    if (!s->top)
        s->top = node;
    else
    {
        current = s->top;
        while (current->next)
            current = current->next;
        current->next = node;
    }
    s->size++;
    return (1);
}

int stack_has(t_stack *s, int value)
{
    t_node *current;

    current = s->top;
    while (current)
    {
        if (current->value == value)
            return (1);
        current = current->next;
    }
    return (0);
}

void stack_free(t_stack *s)
{
    t_node *tmp;

    while (s->top)
    {
        tmp = s->top->next;
        free(s->top);
        s->top = tmp;
    }
    s->size = 0;
}
