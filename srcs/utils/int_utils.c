
#include <stdlib.h>
#include <limits.h>
size_t	get_int_maxlen(void)
{
	static size_t	maxlen = 0;
	int				int_max;

	if (maxlen == 0)
	{
		int_max = INT_MAX;
		while (int_max)
		{
			int_max /= 10;
			maxlen++;
		}
	}
	return (maxlen);
}

int	is_integer(long num, char *end)
{
	return ((num >= INT_MIN && num <= INT_MAX) && !(*end));
}

long	ft_strtoi_as_long(char *str, char *end)
{
	long	result;
	int		sign;
	size_t	num_len;

	result = 0;
	sign = 1;
	while ((*str >= 9 && *str <= 13) || *str == ' ')
		str++;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	num_len = 0;
	while (*str >= '0' && *str <= '9')
	{
		if (num_len > get_int_maxlen())
			break ;
		result = result * 10 + (*str - '0');
		str++;
		num_len++;
        if(num_len > 1 && result == 0)
            num_len--;
	}
	*end = *str;
	return (result * sign);
}
