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
    size_t  stack_size;
    size_t  chunk_size;
    size_t  i;

    if(!a || !*a || !b)
        return ;
    stack_size = stack_len(a);
    chunk_size = chunk_sizer(stack_size);
    i = 0;
    while (i < chunk_size)
    {
        push(b, a, 'a', counter);
    }


}