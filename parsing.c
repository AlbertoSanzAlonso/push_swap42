/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:41:15 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/05 23:43:00 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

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

int	args_dup(int *arr, int n)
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

int	parse_args(int argc, char **argv, int *arr, t_ctx *ctx)
{
	int	i;
	int	k;

	i = 1;
	k = 0;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			i++;
			continue ;
		}
		if (!is_valid_int(argv[i]) || !safe_atoi(argv[i], &arr[k]))
			return (write(2, "Error\n", 6), 0);
		k++;
		i++;
	}
	ctx->n = k;
	if (args_dup(arr, ctx->n))
		return (write(2, "Error\n", 6), 0);
	return (1);
}
