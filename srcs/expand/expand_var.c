#include "expand.h"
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
		return (larena_strlcpy(&sh->arena, src, 2));
	}
	n = name_len(src + 1);
	*len = n + 1;
	key = larena_strlcpy(&sh->arena, src + 1, n + 1);
	val = NULL;
	if (sh->env)
		val = ft_get_env(sh->env, key);
	if (!val)
		return (larena_strlcpy(&sh->arena, "", 1));
	return (larena_strlcpy(&sh->arena, val, ft_strlen(val) + 1));
}
