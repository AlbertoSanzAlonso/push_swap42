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
    t_ctx	    ctx;
    int         *arr;
    
    if (argc < 2)
        return (0);
    arr = malloc(sizeof(int) * (argc - 1));
    if (!arr)
        return (1);
    if (!parse_args(argc, argv, arr, &ctx))
    {
        write(2, "Error\n", 6);
        free(arr);
        return (1);
    }
    init_ctx(&ctx);
    memset(&ctx.ops, 0, sizeof(ctx.ops));
    arr = parse_args(argc, argv, arr, &ctx);
    ctx.disorder = compute_disorder(arr, ctx.n);
    if (ctx.disorder == 0.0f)
    {
        if (ctx.bench)
            print_bench(&ctx);
        free(arr);
        return (0);
    }
    
    return (0);
}
