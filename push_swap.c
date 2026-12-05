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

int	main(int argc, char **argv)
{
    t_ctx	ctx;
    int		i;

    init_ctx(&ctx);
    i = parse_flags(argc, argv, &ctx);
    ctx.a = stack_init(argc, argv, i);
    if (!ctx.a)
    {
        write(2, "Error\n", 6);
        return (1);
    }
    compute_strategy(&ctx);
    free_stack(&ctx.a);
    free_stack(&ctx.b);
    return (0);
}
