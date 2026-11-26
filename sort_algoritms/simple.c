/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 07:57:33 by asanz-al          #+#    #+#             */
/*   Updated: 2026/11/26 12:39:21 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	simple_sort_two(t_stack **a, t_opscount *counter)
{
	if (stack_len(*a) == 1)
		return ;
	else
	{
		while (*a)
		{
			if ((*a)->number > (*a)->next->number)
				swap(a);
			*a = (*a)->next;
		}
	}
}

static void	simple_sort_three(t_stack **a, t_opscount *counter)
{
	t_stack	*first;
	t_stack	*second;
	t_stack	*third;
	t_stack	*current;

	first = *a;
	second = (*a)->next;
	third = second->next;
	current = NULL;
	if (first > second && second > third)
	{
		reverse_rot(&a, &counter);
		swap(&a, &counter);
	}
	if (first < second && second > third)
	{
		rotate_up(&a, &counter);
		swap(&a, &counter);
	}
	if (first < second && second > third)
		rotate_up(&a, &counter);
}

static int	swap_push(t_stack **dst, t_stack **src, t_opscount *counter)
{
	int	changes;

	changes = 0;
	while (*src && (*src)->next)
	{
		if ((*src)->number > (*src)->next->number)
		{
			swap(&src, &counter);
			changes++;
		}
		push(&dst, &src, &counter);
	}
	if (*src)
	{
		push(&dst, &src, &counter);
	}
	return (changes);
}

static void	simple_sort_big(t_stack **b, t_stack **a, t_opscount *counter)
{
	int	changes;

	if (!a || !*a || !b)
		return ;
	changes = 1;
	while (changes > 0 && *a)
	{
		changes = swap_push(&b, &a, &counter);
		changes = swap_push(&a, &b, &counter);
	}
}

void	simple_sort(t_stack **b, t_stack **a, t_opscount **counter)
{
	if (!a || !b)
		return ;
	if (stack_len(a) > 3)
		simple_sort_big(&b, &a, &counter);
	if (stack_len(a) == 2)
		simple_sort_two(&a, &counter);
	if (stack_len(a) == 3)
		simple_sort_three(&a, &counter);
}
