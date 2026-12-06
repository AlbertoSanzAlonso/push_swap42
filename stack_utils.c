/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:28:11 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/05 23:34:14 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_len(t_stack *s)
{
	int	len;

	len = 0;
	while (s)
	{
		len++;
		s = s->next;
	}
	return (len);
}

int	is_sorted(t_stack *s)
{
	while (s && s->next)
	{
		if (s->number > s->next->number)
			return (0);
		s = s->next;
	}
	return (1);
}

int	has_dup(t_stack *a, int n)
{
	while (a)
	{
		if (a->number == n)
			return (1);
		a = a->next;
	}
	return (0);
}

void	free_stack(t_stack **s)
{
	t_stack	*tmp;

	while (*s)
	{
		tmp = (*s)->next;
		free(*s);
		*s = tmp;
	}
}

int	max_pos(t_stack *stack)
{
	int	pos;
	int	max_pos;
	int	max;

	pos = 0;
	max_pos = 0;
	if (stack == NULL)
		return (0);
	max = stack->number;
	while (stack)
	{
		if (stack->number > max)
		{
			max = stack->number;
			max_pos = pos;
		}
		pos++;
		stack = stack->next;
	}
	return (max_pos);
}
