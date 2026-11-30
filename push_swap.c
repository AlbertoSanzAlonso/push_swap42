#include "push_swap.h"

static void    init_ctx(t_ctx *ctx)
{   
    ctx->a = NULL;
    ctx->b = NULL;
    ctx->n = 0;
    ctx->disorder = 0.0f;
    ctx->strategy = STRAT_ADAPTIVE;
    ctx->bench = 0;
}

int main(int argc, char **argv)
{
    t_ctx	ctx;
    t_opscount	*counter;
    t_stack    *a;
    t_stack    *b;
    int i;
    int arr[argc - 1];
    
    if (argc < 2)
        return (0);
    a = NULL;
    b = NULL;
    init_ctx(&ctx);
    memset(&ctx.ops, 0, sizeof(ctx.ops));
    counter = &ctx.ops;
    parse_args(argc, argv, arr);
    if (has_duplicates(arr, argc - 1))
    {
        write(2, "Error\n", 6);
        return (1);
    }







return (0);
}
