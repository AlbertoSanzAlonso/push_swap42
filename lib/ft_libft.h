/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_libft.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asanz-al <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 22:55:45 by asanz-al          #+#    #+#             */
/*   Updated: 2026/12/08 22:20:00 by asanz-al         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_LIBFT_H
# define FT_LIBFT_H

# include <stddef.h>

void	*ft_calloc(size_t nmemb, size_t size);
char	**ft_split(char const *s, char delimiter);
int		ft_strcmp(char *s1, char *s2);
size_t	ft_strlen(const char *s);

#endif
