#include <stdlib.h>
#include "libft.h"

char	*ft_strndup(const char *s, size_t n)
{
	size_t	size;
	char	*dst;

	size = ft_strlen(s) + 1;
	if (size > n)
		size = n + 1;
	dst = malloc(size);
	if (!dst)
		return (NULL);
	ft_strlcpy(dst, s, size);
	return (dst);
}
