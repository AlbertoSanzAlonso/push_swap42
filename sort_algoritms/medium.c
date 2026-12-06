/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 17:24:52 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/06 17:24:56 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	chunk_sizer(int stack_size)
{
	if (stack_size <= 10)
		return (stack_size);
	if (stack_size <= 100)
		return (stack_size / 5);
	if (stack_size <= 500)
		return (stack_size / 11);
	return (50);
}

static void	push_chunks(t_stack **a, t_stack **b, int chunk_size,
	t_opscount *counter)
{
	int	chunk_limit;
	int	stack_size;

	chunk_limit = chunk_size;
	stack_size = stack_len(*a);
	while (*a)
	{
		while (*a && (*a)->number >= chunk_limit)
			rotate(a, 'a', counter);
		push(b, a, 'a', counter);
		if (*b && (*b)->next
			&& (*b)->number < chunk_limit - (chunk_size / 2))
			rotate(b, 'b', counter);
		if (*a && chunk_limit < stack_size)
			chunk_limit += chunk_size;
	}
}

static void	restore_stack(t_stack **a, t_stack **b, t_opscount *counter)
{
	while (*b)
	{
		while (max_pos(*b) != 0)
			rotate(b, 'b', counter);
		push(a, b, 'b', counter);
	}
}

void	sort_medium(t_stack **a, t_stack **b, t_opscount *counter)
{
	int	stack_size;
	int	chunk_size;

	if (!a || !*a || !b)
		return ;
	stack_size = stack_len(*a);
	chunk_size = chunk_sizer(stack_size);
	push_chunks(a, b, chunk_size, counter);
	restore_stack(a, b, counter);
}
