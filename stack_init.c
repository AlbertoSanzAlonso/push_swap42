#include "push_swap.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

static	t_stack	*new_node(int n)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
	memset(node, 0, sizeof(t_stack));
	node->number = n;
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

static int add_tokens(t_stack **a, char **nbs)
{
	int		j;
	int		n;
	t_stack	*node;

	j = 0;
	while (nbs[j])
	{
		if (is_valid_int(nbs[j]))
		{
			if (!safe_atoi(nbs[j], &n) || has_dup(*a, n))
			{
				free_stack(a);
				return (free_split(nbs), 0);
			}
			else
			{
				node = new_node(n);
				add_back(a, node);
			}
		}
		else
		{
			free_stack(a);
			return (free_split(nbs), 0);
		}
		j++;
	}
	return (1);
}

t_stack	*stack_init(int argc, char **argv, int i)
{
	t_stack		*a;
	char		**nbs;
	int			j;

	a = NULL;
	while (i < argc)
	{
		nbs = split(argv[i], ' ');
		if (argv[i][0])
		{
			j = 0;
			if (!add_tokens(&a, nbs))
				return (NULL);			
			j++;	
		}
		free_split(nbs);
		i++;
	}
	return (a);
}
