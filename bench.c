/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmarti2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 12:29:04 by anmarti2          #+#    #+#             */
/*   Updated: 2026/12/07 12:29:05 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	*strat_name(t_ctx *ctx)
{
	if (ctx->strategy == STRAT_SIMPLE)
		return ("Simple");
	if (ctx->strategy == STRAT_MEDIUM)
		return ("Medium");
	if (ctx->strategy == STRAT_COMPLEX)
		return ("Complex");
	return ("Adaptive");
}

static char	*complexity(t_ctx *ctx)
{
	if (ctx->strategy == STRAT_SIMPLE)
		return ("O(n^2)");
	if (ctx->strategy == STRAT_MEDIUM)
		return ("O(n\xe2\x88\x9an)");
	if (ctx->strategy == STRAT_COMPLEX)
		return ("O(n log n)");
	if (ctx->disorder < 0.2f)
		return ("O(n)");
	if (ctx->disorder < 0.5f)
		return ("O(n\xe2\x88\x9an)");
	return ("O(n log n)");
}

static void	print_ops_1(t_opscount *o)
{
	put_str("[bench] sa: ");
	put_nbr(o->sa);
	put_str(" sb: ");
	put_nbr(o->sb);
	put_str(" ss: ");
	put_nbr(o->ss);
	put_str(" pa: ");
	put_nbr(o->pa);
	put_str(" pb: ");
	put_nbr(o->pb);
	put_str("\n");
}

static void	print_ops_2(t_opscount *o)
{
	put_str("[bench] ra: ");
	put_nbr(o->ra);
	put_str(" rb: ");
	put_nbr(o->rb);
	put_str(" rr: ");
	put_nbr(o->rr);
	put_str(" rra: ");
	put_nbr(o->rra);
	put_str(" rrb: ");
	put_nbr(o->rrb);
	put_str(" rrr: ");
	put_nbr(o->rrr);
	put_str("\n");
}

void	print_bench(t_ctx *ctx)
{
	put_str("[bench] disorder: ");
	put_disorder(ctx->disorder);
	put_str("\n[bench] strategy: ");
	put_str(strat_name(ctx));
	put_str(" / ");
	put_str(complexity(ctx));
	put_str("\n[bench] total_ops: ");
	put_nbr(total_ops(&ctx->ops));
	put_str("\n");
	print_ops_1(&ctx->ops);
	print_ops_2(&ctx->ops);
}
