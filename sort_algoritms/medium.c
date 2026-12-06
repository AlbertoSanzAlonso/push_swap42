#include "../push_swap.h"

static int chunk_sizer(int stack_size)
{
    if (stack_size <= 10)
        return (stack_size);
    if (stack_size <= 100)
        return (stack_size / 5);
    if (stack_size <= 500)
        return (stack_size / 11);
    return (50);
}

void    sort_medium(t_stack **a, t_stack **b, t_opscount *counter)
{
    int	stack_size;
    int	chunk_size;
    int	chunk_limit;
    int	i;

    if (!a || !*a || !b)
        return ;
    stack_size = stack_len(*a);
    chunk_size = chunk_sizer(stack_size);
    chunk_limit = chunk_size;
    i = 0;
    while (*a)
    {
        while ((*a)->number >= chunk_limit)
            rotate(a, 'a', counter);
        push(b, a, 'a', counter);
        i++;
        if (*b && (*b)->next)
        {
            if ((*b)->number < chunk_limit - (chunk_size / 2))
                rotate(b, 'b', counter);
        }
        if (i == chunk_limit && chunk_limit < stack_size)
            chunk_limit += chunk_size;
    }
    while (*b)
    {
        while (max_pos(*b) != 0)
            rotate(b, 'b', counter);
        push(a, b, 'b', counter);
    }
}