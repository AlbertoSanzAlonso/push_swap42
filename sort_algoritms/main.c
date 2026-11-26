#include "../push_swap.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

static t_stack	*t_new_node(int n)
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

static int	t_len(t_stack *s)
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

static int	t_is_sorted(t_stack *s)
{
	while (s && s->next)
	{
		if (s->number > s->next->number)
			return (0);
		s = s->next;
	}
	return (1);
}

static void	t_free_stack(t_stack **s)
{
	t_stack	*tmp;

	while (*s)
	{
		tmp = (*s)->next;
		free(*s);
		*s = tmp;
	}
}

static int	t_parse_int(const char *s, int *out)
{
	long	n;
	int		sign;
	int		i;

	i = 0;
	sign = 1;
	n = 0;
	if (s[i] == '-' || s[i] == '+')
		if (s[i++] == '-')
			sign = -1;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		n = n * 10 + (s[i++] - '0');
		if (n * sign > INT_MAX || n * sign < INT_MIN)
			return (0);
	}
	*out = (int)(n * sign);
	return (1);
}

static int	t_has_dup(t_stack *a, int n)
{
	while (a)
	{
		if (a->number == n)
			return (1);
		a = a->next;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_stack		*a;
	t_stack		*b;
	t_stack		*tmp;
	t_opscount	ops;
	int			n;
	int			i;

	a = NULL;
	b = NULL;
	memset(&ops, 0, sizeof(t_opscount));
	i = 1;
	while (i < argc)
	{
		if (!t_parse_int(argv[i], &n) || t_has_dup(a, n))
		{
			fprintf(stderr, "Error\n");
			t_free_stack(&a);
			return (1);
		}
		t_add_back(&a, t_new_node(n));
		i++;
	}
	complex_sort(&a, &b, &ops);
	tmp = a;
	fprintf(stderr, "Stack A: ");
	while (tmp && t_len(a) <= 20)
	{
		fprintf(stderr, "%d ", tmp->number);
		tmp = tmp->next;
	}
	fprintf(stderr, "\nOps: %d\n", ops.pa);
	fprintf(stderr, "\n%s\n", (t_is_sorted(a) && !b) ? "OK" : "KO");
	t_free_stack(&a);
	t_free_stack(&b);
	return (0);
}
