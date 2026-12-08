/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:27:22 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/07 13:12:53 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "lib/ft_libft.h"
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>

// Types

typedef enum e_strategy
{
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX,
	STRAT_ADAPTIVE
}	t_strategy;

typedef struct s_stack
{
	int				number;
	int				rel_pos;
	struct s_stack	*next;
}	t_stack;

typedef struct s_opscount
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_opscount;

typedef struct s_ctx
{
	t_stack		*a;
	t_stack		*b;
	t_opscount	ops;
	int			n;
	float		disorder;
	t_strategy	strategy;
	int			bench;
}	t_ctx;

// Parsing

int		parse_args(int argc, char **argv, int *arr, t_ctx *ctx);
int		parse_flags(int argc, char **argv, t_ctx *ctx);

// Utils

int		stack_len(t_stack *s);
int		is_sorted(t_stack *s);
int		has_dup(t_stack *a, int n);
void	free_stack(t_stack **s);
int		max_pos(t_stack *stack);
void	stack_index(t_stack **node);
float	compute_disorder(t_stack *stack, int n);
void	free_split(char **stack);
t_stack	*stack_init(int argc, char **argv, int i);
int		is_valid_int(char *s);
int		safe_atoi(char *s, int *out);
void	compute_strategy(t_ctx *ctx);

// Operations

void	push(t_stack **dst, t_stack **src, char letter, t_opscount *counter);
void	rotate(t_stack **stack, char letter, t_opscount *counter);
void	rotate_all(t_stack **b, t_stack **a, t_opscount *counter);
void	rotate_rev(t_stack **stack, char letter, t_opscount *counter);
void	rotate_rev_all(t_stack **b, t_stack **a, t_opscount *counter);
void	swap(t_stack **stack, char letter, t_opscount *counter);
void	swap_all(t_stack **b, t_stack **a, t_opscount *counter);

// Algoritms

void	simple_sort(t_stack **b, t_stack **a, t_opscount *counter);
void	sort_medium(t_stack **a, t_stack **b, t_opscount *counter);
void	complex_sort(t_stack **a, t_stack **b, t_opscount *ops_counter);

// Bench

void	put_str(char *s);
void	put_nbr(int n);
void	put_disorder(float d);
int		total_ops(t_opscount *o);
void	print_bench(t_ctx *ctx);
float	list_disorder(t_stack *a);

#endif
