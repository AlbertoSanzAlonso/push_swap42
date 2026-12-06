/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:26:42 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/05 23:35:31 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	init_ctx(t_ctx *ctx)
{
	ctx->a = NULL;
	ctx->b = NULL;
	ctx->n = 0;
	ctx->disorder = 0.0f;
	ctx->strategy = STRAT_ADAPTIVE;
	ctx->bench = 0;
	ctx->ops.sa = 0;
	ctx->ops.sb = 0;
	ctx->ops.ss = 0;
	ctx->ops.pa = 0;
	ctx->ops.pb = 0;
	ctx->ops.ra = 0;
	ctx->ops.rb = 0;
	ctx->ops.rr = 0;
	ctx->ops.rra = 0;
	ctx->ops.rrb = 0;
	ctx->ops.rrr = 0;
}

void	compute_strategy(t_ctx *ctx)
{
	if (!ctx || !ctx->a)
		return ;
	if (is_sorted(ctx->a))
		return ;
	if (ctx->strategy == STRAT_SIMPLE)
		simple_sort(&ctx->b, &ctx->a, &ctx->ops);
	else if (ctx->strategy == STRAT_MEDIUM)
		sort_medium(&ctx->a, &ctx->b, &ctx->ops);
	else if (ctx->strategy == STRAT_COMPLEX)
		complex_sort(&ctx->a, &ctx->b, &ctx->ops);
	else
		simple_sort(&ctx->b, &ctx->a, &ctx->ops);
}

int	main(int argc, char **argv)
{
	t_ctx	ctx;
	int		i;

	if (argc < 2)
		return (0);
	init_ctx(&ctx);
	i = parse_flags(argc, argv, &ctx);
	if (i < 0)
		return (write(2, "Error\n", 6), 1);
	if (i >= argc)
		return (0);
	ctx.a = stack_init(argc, argv, i);
	if (!ctx.a)
		return (write(2, "Error\n", 6), 1);
	compute_strategy(&ctx);
	free_stack(&ctx.a);
	free_stack(&ctx.b);
	return (0);
}
