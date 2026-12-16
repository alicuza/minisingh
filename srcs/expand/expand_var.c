#include "expand_internal.h"
#include "env.h"
#include "larena.h"
#include "libft.h"

static bool	is_name_start(char c)
{
	return (ft_isalpha(c) || c == '_');
}

static bool	is_name_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

static size_t	name_len(char *src)
{
	size_t	i;

	i = 0;
	while (is_name_char(src[i]))
		i++;
	return (i);
}

static char	*arena_copy(t_shell *sh, char *src, size_t len)
{
	char	*dst;

	dst = larena_alloc(&sh->arena, len + 1, 1);
	ft_memcpy(dst, src, len);
	dst[len] = '\0';
	return (dst);
}

char	*expand_var(t_shell *sh, char *src, size_t *len)
{
	char	*val;
	char	*key;
	size_t	n;

	if (src[1] == '?')
	{
		*len = 2;
		return (larena_itoa(&sh->arena, sh->status));
	}
	if (!is_name_start(src[1]))
	{
		*len = 1;
		return (arena_copy(sh, src, 1));
	}
	n = name_len(src + 1);
	*len = n + 1;
	key = arena_copy(sh, src + 1, n);
	val = NULL;
	if (sh->env)
		val = ft_get_env(sh->env, key);
	if (!val)
		return (arena_copy(sh, "", 0));
	return (arena_copy(sh, val, ft_strlen(val)));
}
