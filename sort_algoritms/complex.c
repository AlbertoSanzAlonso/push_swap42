/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 20:27:30 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/08 22:20:00 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	chunk_sizer(int stack_size)
{
	if (stack_size <= 100)
		return (stack_size / 6 + 1);
	return (stack_size / 13 + 1);
}

static void	push_chunks(t_stack **a, t_stack **b,
	t_opscount *counter, int size)
{
	int	i;
	int	chunk;

	i = 0;
	chunk = chunk_sizer(size);
	while (*a)
	{
		if ((*a)->rel_pos <= i)
		{
			push(b, a, 'a', counter);
			if (*b && (*b)->next)
				rotate(b, 'b', counter);
			i++;
		}
		else if ((*a)->rel_pos <= i + chunk)
		{
			push(b, a, 'a', counter);
			i++;
		}
		else
			rotate(a, 'a', counter);
	}
}

static int	get_max_position(t_stack *b)
{
	int	position;
	int	max_position;
	int	max_value;

	position = 0;
	max_position = 0;
	max_value = b->rel_pos;
	while (b)
	{
		if (b->rel_pos > max_value)
		{
			max_value = b->rel_pos;
			max_position = position;
		}
		position++;
		b = b->next;
	}
	return (max_position);
}

static void	restore_stack(t_stack **a, t_stack **b, t_opscount *counter)
{
	int	position;
	int	len;

	while (*b)
	{
		position = get_max_position(*b);
		len = stack_len(*b);
		if (position <= len / 2)
		{
			while (position-- > 0)
				rotate(b, 'b', counter);
		}
		else
		{
			position = len - position;
			while (position-- > 0)
				rotate_rev(b, 'b', counter);
		}
		push(a, b, 'b', counter);
	}
}

void	complex_sort(t_stack **a, t_stack **b, t_opscount *ops_counter)
{
	int	stack_size;

	if (!a || !*a || !b)
		return ;
	stack_size = stack_len(*a);
	push_chunks(a, b, ops_counter, stack_size);
	restore_stack(a, b, ops_counter);
}
