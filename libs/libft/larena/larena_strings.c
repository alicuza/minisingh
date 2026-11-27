#include "../libft.h"
#include "larena.h"

void	*larena_memcpy(t_larena *a, void *src, size_t size)
{
	(void)a;
	(void)src;
	(void)size;
	return (NULL);
}

void	*larena_memset(t_larena *a, int c, size_t size)
{
	(void)a;
	(void)c;
	(void)size;
	return (NULL);
}

char	*larena_strlcpy(t_larena *a, const char *src, size_t size)
{
	char	*dst;

	dst = larena_alloc(a, size, 1);
	ft_strlcpy(dst, src, size);
	return (dst);
}

char	*larena_itoa(t_larena *a, int n)
{
	(void)a;
	(void)n;
	return (NULL);
}
