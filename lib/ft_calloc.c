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
