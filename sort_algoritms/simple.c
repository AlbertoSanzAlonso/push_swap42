/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 07:57:33 by asanz-al          #+#    #+#             */
/*   Updated: 2026/11/29 00:00:00 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	is_sorted_three(t_stack *a)
{
	if (!a || !a->next)
		return (1);
	if (!a->next->next)
		return (a->number < a->next->number);
	return (a->number < a->next->number
		&& a->next->number < a->next->next->number);
}

static void	simple_sort_two(t_stack **a, t_opscount *counter)
{
	if (*a && (*a)->next && (*a)->number > (*a)->next->number)
		swap(a, 'a', counter);
}

static void	simple_sort_three(t_stack **a, t_opscount *counter)
{
	while (!is_sorted_three(*a))
	{
		if ((*a)->number > (*a)->next->number)
			swap(a, 'a', counter);
		if (!is_sorted_three(*a)
			&& (*a)->next->number > (*a)->next->next->number)
			rotate_rev(a, 'a', counter);
	}
}

static int	get_min_position(t_stack *a)
{
	int	position;
	int	minimum;
	int	index;

	position = 0;
	index = 0;
	minimum = a->number;
	while (a)
	{
		if (a->number < minimum)
		{
			minimum = a->number;
			position = index;
		}
		index++;
		a = a->next;
	}
	return (position);
}

void	simple_sort(t_stack **b, t_stack **a, t_opscount *counter)
{
	int	len;
	int	position;

	if (!a || !b)
		return ;
	len = stack_len(*a);
	if (len <= 1)
		return ;
	while (stack_len(*a) > 3)
	{
		len = stack_len(*a);
		position = get_min_position(*a);
		if (position <= len / 2)
		{
			while (position-- > 0)
				rotate(a, 'a', counter);
		}
		else
		{
			position = len - position;
			while (position-- > 0)
				rotate_rev(a, 'a', counter);
		}
		push(b, a, 'a', counter);
	}
	if (stack_len(*a) == 2)
		simple_sort_two(a, counter);
	else if (stack_len(*a) == 3)
		simple_sort_three(a, counter);
	while (*b)
		push(a, b, 'b', counter);
}
