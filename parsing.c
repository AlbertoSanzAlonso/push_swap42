/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmarti2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:41:41 by anmarti2          #+#    #+#             */
/*   Updated: 2026/11/30 11:41:55 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_args(int argc, char **argv, int *arr)
{
	int	i;
	int	k;

	i = 1;
	k = 0;
	while (i < argc)
	{
		if (!parse_one(argv[i], arr, &k))
			return (0);
		i++;
	}
	return (1);
}

void	free_split(char **s)
{
	int	i;

	i = 0;
	if (!s)
		return ;
	while (s[i])
	{
		free(s[i]);
		i++;
	}
	free(s);
}

int	counted_args(char *s)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != ' ' && (i == 0 || s[i - 1] == ' '))
			count++;
		i++;
	}
	return (count);
}

int	count_total(int ac, char **av)
{
	int	i;
	int	n;
	int	total;

	i = 1;
	total = 0;
	while (i < ac)
	{
		n = counted_args(av[i]);
		if (n == 0)
			return (0);
		total += n;
		i++;
	}
	return (total);
}

int	parse_one(char *arg, int *arr, int *k)
{
	int		i;
	char	**split;

	i = 0;
	split = ft_split(arg, ' ');
	if (!split)
		return (0);
	while (split[i])
	{
		if (!is_valid_int(split[i]))
		{
			free_split(split);
			return (0);
		}
		if (!safe_atoi(split[i], &arr[*k]))
		{
			free_split(split);
			return (0);
		}
		*k += 1;
		i++;
	}
	free_split(split);
	return (1);
}
