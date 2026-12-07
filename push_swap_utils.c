/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 17:04:21 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/07 13:26:25 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static float	count_inversions(t_stack *stack, float *mistakes)
{
	t_stack	*i;
	t_stack	*j;
	float	total_pairs;

	total_pairs = 0;
	i = stack;
	while (i && i->next)
	{
		j = i->next;
		while (j)
		{
			total_pairs++;
			if (i->number > j->number)
				(*mistakes)++;
			j = j->next;
		}
		i = i->next;
	}
	return (total_pairs);
}

float	compute_disorder(t_stack *stack, int n)
{
	float	mistakes;
	float	total_pairs;

	if (!stack || n < 2)
		return (0.0f);
	mistakes = 0;
	total_pairs = count_inversions(stack, &mistakes);
	return (mistakes / total_pairs);
}

void	free_split(char **stack)
{
	int	i;

	if (!stack)
		return ;
	i = 0;
	while (stack[i])
	{
		free(stack[i]);
		i++;
	}
	free(stack);
}

float	list_disorder(t_stack *stack)
{
	float	mistakes;
	float	total_pairs;

	mistakes = 0;
	total_pairs = count_inversions(stack, &mistakes);
	if (total_pairs == 0)
		return (0.0f);
	return (mistakes / total_pairs);
}
