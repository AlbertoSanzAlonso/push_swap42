/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Updated: 2026/11/29 00:00:00 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include "lib/ft_printf.h"

// Types

typedef enum e_strategy
{
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX,
	STRAT_ADAPTIVE
} t_strategy;

typedef struct s_stack
{
	int				number;
	int				rel_pos;
	struct s_stack	*next;
} t_stack;

typedef struct s_opscount
{
	int sa;
	int sb;
	int ss;
	int pa;
	int pb;
	int ra;
	int rb;
	int rr;
	int rra;
	int rrb;
	int rrr;
} t_opscount;

typedef struct s_ctx
{
	t_stack		*a;
	t_stack		*b;
	int			n;
	float		disorder;
	t_opscount	ops;
	t_strategy	strategy;
	int			bench;
} t_ctx;

// Parsing

int		safe_atoi(char *s, int *out);
int		is_valid_int(char *s);
int		parse_args(int argc, char **argv, int *arr);
int		has_duplicates(int *arr, int n);

// Utils

char	**ft_split(char const *s, char c);
char	*ft_strtrim(char const *s1, char const *set);
int		ft_printf(const char *format, ...);
int		stack_len(t_stack *stack);
float	compute_disorder(t_stack *stack);
void	free_stack(t_stack **stack);

// Operations

void	push(t_stack **dst, t_stack **src, char letter, t_opscount *ops_counter);
void	rotate(t_stack **stack, char letter, t_opscount *ops_counter);
void	rotate_all(t_stack **b, t_stack **a, t_opscount *ops_counter);
void	rotate_rev(t_stack **stack, char letter, t_opscount *ops_counter);
void	rotate_rev_all(t_stack **b, t_stack **a, t_opscount *ops_counter);
void	swap(t_stack **stack, char letter, t_opscount *ops_counter);
void	swap_all(t_stack **b, t_stack **a, t_opscount *ops_counter);

// Algorithms

void	complex_sort(t_stack **a, t_stack **b, t_opscount *ops_counter);
void	sorter(t_stack **a, t_stack **b, t_opscount *ops_counter, int max_bits);
void	simple_sort(t_stack **b, t_stack **a, t_opscount *counter);

#endif
