
#include "utils.h"
#include "libft.h"

char	*ft_strjoin_char(char const *s1, char const *s2, char sep)
{
	size_t	len;
	char	*joined;

	if (!s1 || !s2 )
		return (NULL);
	len = ft_strlen(s1);
	len++;
	len += ft_strlen(s2);
	joined = (char *)malloc(sizeof(char) * (len + 1));
	if (!joined)
		return (NULL);
	len = 0;
	while (*s1)
		joined[len++] = *(s1++);
	joined[len++] = sep;
	while (*s2)
		joined[len++] = *(s2++);
	joined[len] = '\0';
	return (joined);
}

char *ft_strnjoin_char(char *s1, size_t n, char *s2, char sep)
{
	char	ch;
	char	*join;

	ch = *(s1+n);
	*(s1+n)= '\0';
	join = ft_strjoin_char(s1,s2,sep);
	*(s1+n)=ch;
	return (join);
}