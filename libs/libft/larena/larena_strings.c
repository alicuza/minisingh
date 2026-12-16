#include <stdint.h>
#include "../libft.h"
#include "larena.h"

void	*larena_memcpy(t_larena *a, const void *src, size_t size)
{
	void	*dst;

	dst = larena_alloc(a, size, _Alignof(void *));
	ft_memcpy(dst, src, size);
	return (dst);
}

void	*larena_memset(t_larena *a, int c, size_t size)
{
	void	*dst;

	dst = larena_alloc(a, size, _Alignof(void *));
	ft_memset(dst, c, size);
	return (dst);
}

char	*larena_strlcpy(t_larena *a, const char *src, size_t size)
{
	char	*dst;

	dst = larena_alloc(a, size, 1);
	if (size == 0)
	{
		dst[0] = '\0';
		return (dst);
	}
	ft_strlcpy(dst, src, size);
	return (dst);
}

static size_t	larena_digits(int64_t num)
{
	size_t	i;

	i = 0;
	if (num <= 0)
		i = 1;
	while (num)
	{
		num /= 10;
		i++;
	}
	return (i);
}

char	*larena_itoa(t_larena *a, int n)
{
	int64_t	value;
	size_t	len;
	char	*dst;

	value = n;
	len = larena_digits(value);
	dst = larena_alloc(a, len + 1, 1);
	if (value < 0)
	{
		dst[0] = '-';
		value = -value;
	}
	dst[len] = '\0';
	if (value == 0)
		dst[len - 1] = '0';
	while (value)
	{
		len--;
		dst[len] = (char)((value % 10) + 48);
		value /= 10;
	}
	return (dst);
}
