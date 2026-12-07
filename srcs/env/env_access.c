/* ------------------------------------------------------------------ */
/* env_access — lookup, update, removal                               */
/* ------------------------------------------------------------------ */
#include "env.h"
#include "libft.h"

//env_get(env, key)
  //Walk env's list for an exact key match; return the value (borrowed).

char	*ft_get_env(t_env *env, char *key)
{
	t_env_entry	*temp;

	temp = env->head;
	while (temp)
	{
		if (ft_strncmp(temp->key, key, ft_strlen(key)) == 0)
			return temp->val;
		temp = temp->next;
	}
	return (NULL);
}
//env_set(env, key, val, sh)
  //Replace the matching key's value, or append a new entry when absent.

/**
 * Creates or updates an environment entry.
 * Duplicates key and val internally.
 * The caller retains ownership of both arguments.
 * on error returns 1
 */
int	ft_set_env(t_shell *sh, char *key, char *val)
{
	t_env_entry	*temp;
	char		*dup;

	temp = sh->env->head;

	while (temp)
	{
		if (ft_strncmp(temp->key, key, ft_strlen(key)) == 0)
		{
			dup = ft_strdup(val);
			if (dup == NULL)
				return (1);
			free(temp->val);
			temp->val = dup;
			return (0);
		}
		temp = temp->next;
	}
	temp = env_new_entry_kv(key,val);
	if (temp== NULL)
		return (1);
	add_back_env_entry(&sh->env->head, &sh->env->end, temp);
	return (0);
}

//env_unset(env, key)
//  Unlink and free the matching entry. Missing key is silent.
