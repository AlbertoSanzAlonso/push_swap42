/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 07:57:33 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/08 22:15:00 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	simple_sort_three(t_stack **a, t_opscount *counter)
{
	int	first;
	int	second;
	int	third;

	first = (*a)->number;
	second = (*a)->next->number;
	third = (*a)->next->next->number;
	if (first > second && second < third && first < third)
		swap(a, 'a', counter);
	else if (first > second && second > third)
	{
		swap(a, 'a', counter);
		rotate_rev(a, 'a', counter);
	}
	else if (first > second && second < third && first > third)
		rotate(a, 'a', counter);
	else if (first < second && second > third && first < third)
	{
		swap(a, 'a', counter);
		rotate(a, 'a', counter);
	}
	else if (first < second && second > third && first > third)
		rotate_rev(a, 'a', counter);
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

static void	move_min_to_b(t_stack **a, t_stack **b, t_opscount *counter)
{
	int	len;
	int	position;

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

void	simple_sort(t_stack **b, t_stack **a, t_opscount *counter)
{
	if (!a || !b || !*a)
		return ;
	while (stack_len(*a) > 3 && !is_sorted(*a))
		move_min_to_b(a, b, counter);
	if (stack_len(*a) == 2)
	{
		if ((*a)->number > (*a)->next->number)
			swap(a, 'a', counter);
	}
	else if (stack_len(*a) == 3)
		simple_sort_three(a, counter);
	while (*b)
		push(a, b, 'b', counter);
}
