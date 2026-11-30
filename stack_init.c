#include "push_swap.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

static	t_stack	*t_new_node(int n)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
	memset(node, 0, sizeof(t_stack));
	node->number = n;
	return (node);
}

static void	t_add_back(t_stack **s, t_stack *node)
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

int	stack_init(int argc, char **argv, int i)
{
	t_stack		*a;
	t_stack		**tmp;
	char		**nbs;
	int			j;
	int			n;
	t_stack		*node;

	a = NULL;
	while (i < argc)
	{
		nbs = split(argv[i], ' ');
		if (argv[i][0])
		{
			j = 0;
			while (nbs[j])
			{
				if (is_valid_int(nbs[j]))
				{
					if (t_has_dup(a, safe_atoi(nbs[j], &n)))
						return (0);
					else
					{
						node = t_new_node(n);
						t_add_back(&a, node);
					}
				}
				else
					return (0);
			j++;
			}	
		}
		i++;
	}
	return (0);
}
