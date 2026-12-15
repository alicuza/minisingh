/* ------------------------------------------------------------------ */
/* build_envp — array for execve                                      */
/* ------------------------------------------------------------------ */
#include "env.h"
#include "libft.h"
#include <stdlib.h>

int	env_count(t_env *env)
{
	int		count;
	t_env_entry	*temp;

	count = 0;
	temp = env->head;
	while (temp)
	{
		temp = temp->next;
		count++;
	}
	return (count);
}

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

void	freemem(char **mem)
{
	int	i;

	i = 0;
	while (mem[i])
	{
		free(mem[i]);
		i++;
	}
	free(mem);
}

char	**envp(t_env *env)
{
	int		i;
	int		count;
	char      	**ret;
	t_env_entry	*env_cur;

	i = 0;
	count = env_count(env);
	ret = malloc(sizeof(char *) * (count + 1));
	if (ret == NULL)
		return (NULL);
	ret[count] = NULL;
	env_cur = env->head;
	while (i < count && env_cur)
	{
		ret[i] = ft_strjoin_char(env_cur->key,env_cur->val,'=');
		if (ret[i] == NULL)
			return(freemem(ret), NULL); // error handling
		i++;
		env_cur = env_cur->next;
	}
	return (ret);
}
