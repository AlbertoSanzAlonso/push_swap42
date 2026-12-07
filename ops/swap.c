/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 19:37:20 by asanz-al          #+#    #+#             */
/*   Updated: 2026/11/26 13:14:33 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	swap(t_stack **stack, char letter, t_opscount *ops_counter)
{
	t_stack	*first;
	t_stack	*second;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	second = (*stack)->next;
	first->next = second->next;
	second->next = first;
	*stack = second;
	if (letter == 'a')
	{
		write(1, "sa\n", 3);
		ops_counter->sa++;
	}
	else if (letter == 'b')
	{
		write(1, "sb\n", 3);
		ops_counter->sb++;
	}
}

void	swap_all(t_stack **b, t_stack **a, t_opscount *ops_counter)
{
	if (!a || !*a || !(*a)->next || !b || !*b || !(*b)->next)
		return ;
	swap(a, 'r', ops_counter);
	swap(b, 'r', ops_counter);
	write(1, "ss\n", 3);
	ops_counter->ss++;
}
