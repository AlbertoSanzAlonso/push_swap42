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

int	t_is_sorted(t_stack *s)
{
	while (s && s->next)
	{
		if (s->number > s->next->number)
			return (0);
		s = s->next;
	}
	return (1);
}

int	t_has_dup(t_stack *a, int n)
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