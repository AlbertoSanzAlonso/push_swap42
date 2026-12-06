/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/23 19:03:08 by asanz-al          #+#    #+#             */
/*   Updated: 2026/09/29 13:30:36 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include <stdio.h>
#include <unistd.h>
// #include <stdlib.h>

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
/*
int	main(int argc, char *argv[])
{
	if (argc == 3)
	{
		int	res;

		res = ft_strcmp(argv[1], argv[2]);
		if (res == 0)
			printf("Ambos strings son iguales");
		if (res > 0)
			printf("El string 1 es mayor");
		if (res < 0)
			printf("El string 2 es mayor");
		return (0);
	}
	return (1);
}*/
