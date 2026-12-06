/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:27:46 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/05 23:31:47 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

void	stack_index(t_stack **node)
{
	t_stack	*current;
	t_stack	*cmp;
	t_stack	*first;

	if (!node || !*node)
		return ;
	cmp = *node;
	current = *node;
	first = *node;
	while (current)
	{
		current->rel_pos = 0;
		while (cmp)
		{
			if (cmp->number < current->number)
				current->rel_pos++;
			cmp = cmp->next;
		}
		cmp = first;
		current = current->next;
	}
}

static	t_stack	*new_node(int n)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
//	memset(node, 0, sizeof(t_stack));
	node->number = n;
	node->rel_pos = 0;
	node->next = NULL;
	return (node);
}

static void	add_back(t_stack **s, t_stack *node)
{
	t_stack	*tmp;

	if (!*s)
	{
		*s = node;
		return ;
	}
	tmp = *s;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = node;
}

static int	add_tokens(t_stack **a, char **nbs)
{
	int		j;
	int		n;
	t_stack	*node;

	j = 0;
	while (nbs[j])
	{
		if (!is_valid_int(nbs[j]) || !safe_atoi(nbs[j], &n) || has_dup(*a, n))
		{
			free_stack(a);
			return (free_split(nbs), 0);
		}
		node = new_node(n);
		if (!node)
		{
			free_stack(a);
			return (free_split(nbs), 0);
		}
		add_back(a, node);
		j++;
	}
	return (1);
}

t_stack	*stack_init(int argc, char **argv, int i)
{
	t_stack		*a;
	char		**nbs;

	a = NULL;
	while (i < argc)
	{
		nbs = ft_split(argv[i], ' ');
		if (!nbs)
		{
			free_stack(&a);
			return (NULL);
		}
		if (argv[i][0])
		{
			if (!add_tokens(&a, nbs))
				return (NULL);
		}
		free_split(nbs);
		i++;
	}
	stack_index(&a);
	return (a);
}
