/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmarti2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:42:07 by anmarti2          #+#    #+#             */
/*   Updated: 2026/11/30 11:59:08 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	safe_atoi(char *s, int *out)
{
	long	result;
	long	limit;
	int		sign;
	int		i;

	result = 0;
	sign = 1;
	i = 0;
	if (s[i] == '-')
		sign = -1;
	if (s[i] == '-' || s[i] == '+')
		i++;
	limit = 2147483647L + (sign == -1);
	while (s[i] != '\0')
	{
		result = result * 10 + (s[i] - '0');
		if (result > limit)
			return (0);
		i++;
	}
	*out = (int)(result * sign);
	return (1);
}

int	is_valid_int(char *s)
{
	int	i;

	i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (s[i] == '\0')
		return (0);
	while (s[i] != '\0')
	{
		if (s[i] >= '0' && s[i] <= '9')
			i++;
		else
			return (0);
	}
	return (1);
}

int	has_duplicates(int *arr, int n)
{
	int	i;
	int	j;

	i = 0;
	while (i < (n - 1))
	{
		j = i + 1;
		while (j < n)
		{
			if (arr[i] == arr[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

t_stack	*build_stack(int *arr, int n)
{
	if (!arr)
		return (NULL);
	int		i;

	while (arr[i] != '\0')
	{
		
	}
}
