/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 18:32:51 by asanz-al          #+#    #+#             */
/*   Updated: 2026/11/26 13:11:25 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	rotate(t_stack **stack, char letter, t_opscount *ops_counter)
{
	t_stack	*tmp;
	t_stack	*current;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	tmp = *stack;
	current = *stack;
	while (current && current->next != NULL)
		current = current->next;
	*stack = (*stack)->next;
	current->next = tmp;
	tmp->next = NULL;
	if (letter == 'a')
	{
		write(1, "ra\n", 3);
		ops_counter->ra++;
	}
	else if (letter == 'b')
	{
		write(1, "rb\n", 3);
		ops_counter->rb++;
	}
}

void	rotate_all(t_stack **b, t_stack **a, t_opscount *ops_counter)
{
	if (!a || !*a || !(*a)->next || !b || !*b || !(*b)->next)
		return ;
	rotate(a, 'r', ops_counter);
	rotate(b, 'r', ops_counter);
	write(1, "rr\n", 3);
	ops_counter->rr++;
}

static void	rotate_reverse_output(char letter, t_opscount *ops_counter)
{
	if (letter == 'a')
	{
		write(1, "rra\n", 4);
		ops_counter->rra++;
	}
	else if (letter == 'b')
	{
		write(1, "rrb\n", 4);
		ops_counter->rrb++;
	}
}

void	rotate_rev(t_stack **stack, char letter, t_opscount *ops_counter)
{
	t_stack	*last;
	t_stack	*second_last;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	second_last = NULL;
	last = *stack;
	while (last->next)
	{
		second_last = last;
		last = last->next;
	}
	second_last->next = NULL;
	last->next = *stack;
	*stack = last;
	rotate_reverse_output(letter, ops_counter);
}

void	rotate_rev_all(t_stack **b, t_stack **a, t_opscount *ops_counter)
{
	if (!a || !*a || !(*a)->next || !b || !*b || !(*b)->next)
		return ;
	rotate_rev(a, 'r', ops_counter);
	rotate_rev(b, 'r', ops_counter);
	write(1, "rrr\n", 4);
	ops_counter->rrr++;
}
