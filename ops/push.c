/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 16:52:58 by asanz-al          #+#    #+#             */
/*   Updated: 2026/11/26 11:43:07 by anmarti2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	push(t_stack **dst, t_stack **src, char letter, t_opscount *ops_counter)
{
	t_stack	*tmp;

	if (!src || !*src || !dst)
		return ;
	tmp = *src;
	*src = (*src)->next;
	tmp->next = *dst;
	*dst = tmp;
	if (letter == 'a')
	{
		write(1, "pb\n", 3);
		ops_counter->pb++;
	}
	else if (letter == 'b')
	{
		write(1, "pa\n", 3);
		ops_counter->pa++;
	}
}
