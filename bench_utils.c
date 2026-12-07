/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anmarti2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 12:29:10 by anmarti2          #+#    #+#             */
/*   Updated: 2026/12/07 12:29:15 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	put_str(char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	write(2, s, len);
}

void	put_nbr(int n)
{
	char	c;

	if (n >= 10)
		put_nbr(n / 10);
	c = '0' + n % 10;
	write(2, &c, 1);
}

void	put_disorder(float d)
{
	int	hundredths;

	hundredths = (int)(d * 10000.0f + 0.5f);
	put_nbr(hundredths / 100);
	write(2, ".", 1);
	if (hundredths % 100 < 10)
		write(2, "0", 1);
	put_nbr(hundredths % 100);
	write(2, "%", 1);
}

int	total_ops(t_opscount *o)
{
	return (o->sa + o->sb + o->ss + o->pa + o->pb + o->ra + o->rb
		+ o->rr + o->rra + o->rrb + o->rrr);
}
