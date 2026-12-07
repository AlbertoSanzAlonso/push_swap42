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
	if (stack_size <= 100)
	{
		if (stack_size < 5)
			return (1);
		return (stack_size / 5);
	}
	if (stack_size <= 500)
		return (stack_size / 14);
	return (50);
}

static void	push_chunks(t_stack **a, t_stack **b,
	t_opscount *counter, int stack_size)
{
	int	chunk;
	int	lower;
	int	upper;
	int	len;
	int	i;

	chunk = chunk_sizer(stack_size);
	lower = 0;
	upper = chunk;
	while (lower < stack_size)
	{
		if (upper > stack_size)
			upper = stack_size;
		len = stack_len(*a);
		i = 0;
		while (i++ < len && *a)
		{
			if ((*a)->rel_pos >= lower && ((*a)->rel_pos < upper))
				push(b, a, 'a', counter);
			else
				rotate(a, 'a', counter);
		}
		lower = upper;
		upper += chunk;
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
			while (position-- > 0)
				rotate(b, 'b', counter);
		else
		{
			position = len - position;
			while (position-- > 0)
				rotate_rev(b, 'b', counter);
		}
		push(a, b, 'b', counter);
	}
}

void	sort_medium(t_stack **a, t_stack **b, t_opscount *counter)
{
	int	stack_size;

	if (!a || !*a || !b)
		return ;
	stack_size = stack_len(*a);
	push_chunks(a, b, counter, stack_size);
	restore_stack(a, b, counter);
}
