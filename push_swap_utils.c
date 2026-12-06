/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 17:04:21 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/05 23:26:10 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static float	count_inversions(int *arr, int n, float *mistakes)
{
	int		i;
	int		j;
	float	total_pairs;

	total_pairs = 0;
	i = 0;
	while (i < n - 1)
	{
		j = i + 1;
		while (j < n)
		{
			total_pairs++;
			if (arr[i] > arr[j])
				(*mistakes)++;
			j++;
		}
		i++;
	}
	return (total_pairs);
}

float	compute_disorder(int *arr, int n)
{
	float	mistakes;
	float	total_pairs;

	if (!arr || n < 2)
		return (0.0f);
	mistakes = 0;
	total_pairs = count_inversions(arr, n, &mistakes);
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
