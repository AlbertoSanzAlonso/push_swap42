 #include "../push_swap.h"

static size_t chunk_sizer(size_t stack_size)
{
    if (stack_size <= 10)
        return (stack_size);
    if (stack_size <= 100)
        return (stack_size / 5);
    if (stack_size <= 500)
        return (stack_size / 11);
    else
        return (50);
}

void    sort_medium(t_stack **a, t_stack **b, t_opscount *counter)
{
    size_t	stack_size;
    size_t	chunk_size;
    size_t	chunk_limit;
    size_t	i;

    if(!a || !*a || !b)
        return ;
    stack_size = stack_len(a);
    chunk_size = chunk_sizer(stack_size);
    chunk_limit = chunk_size;
    i = 0;
    while (*a != NULL)
    {	
        while ((*a)->number >= chunk_limit)
     		rotate(a, 'a', counter);
	push(b, a, 'a', counter);
	i++;
        if ((*b)->next != NULL)
       	{
		if ((*b)->number < chunk_limit - (chunk_size / 2))
		rotate(b, 'b', counter);
	}
        if (i == chunk_limit && chunk_limit < stack_size)
		chunk_limit += chunk_size;
    }
    while (*b != NULL)
    {
        while (max_pos(b) != 0)
            rotate(b, 'b', counter);
        push(a, b, 'b', counter);
    }
}