/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Updated: 2026/11/26 13:15:39 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include "lib/ft_printf.h"

// Types

typedef	struct	s_stack
{
	int	number;
    int rel_pos;
	struct s_stack	*next;
}	t_stack;

typedef struct s_ctx
{
	t_stack *a;
	t_stack *b;
	int	n;
	float	disorder;
	int	ops[11];
}	t_ctx;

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
}    t_opscount;

// Parsing

int	safe_atoi(char *s, int *out);
int	is_valid_int(char *s);
int	parse_args(int argc, char **argv, int *arr);
int	has_duplicates(int *arr, int n);
<<<<<<< HEAD
float	compute_disorder(f_stack *stack);
void	free_stack(t_stack·**stack);

// Utils

=======
float	compute_disorder(t_stack *stack);
void	free_stack(t_stack **stack);

// Utils

char	**ft_split(char const *s, char c);
void	free_stack(t_stack **stack);
float	compute_disorder(t_stack *stack);
char	*ft_strtrim(char const *s1, char const *set);
int	ft_printf(const char *format, ...);
int    stack_len(t_stack *stack);

// Operations

void	push(t_stack **dst, t_stack **src, char letter, t_opscount *ops_counter);
void	rotate(t_stack **stack, char letter, t_opscount *ops_counter);
void	rotate_all(t_stack **b, t_stack **a, t_opscount *ops_counter);
void	rotate_rev(t_stack **stack, char letter, t_opscount *ops_counter);
void	rotate_rev_all(t_stack **b, t_stack **a, t_opscount *ops_counter);
void	swap(t_stack **stack, char letter, t_opscount *ops_counter);
void	swap_all(t_stack **b, t_stack **a, t_opscount *ops_counter);

// Algoritms

void    complex_sort(t_stack **a, t_stack **b, t_opscount *ops_counter);
void	sorter(t_stack **a, t_stack **b, t_opscount *ops_counter, int max_bits);
void  simple_sort(t_stack **b, t_stack **a, t_opscount *counter);

// Operations

void	push(t_stack **dst, t_stack **src);
void	swap(t_stack **stack);
void	rotate(t_stack **stack);
void	rotate_all(t_stack **b, t_stack **a);
void	rotate_rev(t_stack **stack);
void	rotate_rev_all(t_stack **b, t_stack **a);

// Algoritms

void    complex_sort(t_stack **a, t_stack **b, t_opscount *ops_counter, int max_bits);
void  simple_sort(t_stack **b, t_stack **a, t_opscount *counter);

#endif
