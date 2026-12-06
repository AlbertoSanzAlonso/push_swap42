/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 17:24:00 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/06 17:24:02 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	unsigned char	*p;
	size_t			bytes;
	size_t			i;

	bytes = nmemb * size;
	p = malloc(bytes);
	if (!p)
		return (NULL);
	i = 0;
	while (i < bytes)
	{
		p[i] = 0;
		i++;
	}
	return (p);
}
