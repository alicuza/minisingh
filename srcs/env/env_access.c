/* ------------------------------------------------------------------ */
/* env_access — lookup, update, removal                               */
/* ------------------------------------------------------------------ */
#include "env.h"
#include "libft.h"
#include "utils.h"
#include <stdio.h>

//env_get(env, key)
  //Walk env's list for an exact key match; return the value (borrowed).

char	*ft_get_env(t_env *env, char *key)
{
	t_env_entry	*temp;

	temp = env->head;
	while (temp)
	{
		if (ft_strcmp(temp->key, key) == 0)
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
int	ft_set_env_kv(t_shell *sh, char *key, char *val)
{
	t_env_entry	*temp;
	char		*dup;

	temp = sh->env->head;
	while (temp)
	{
		if (ft_strcmp(temp->key, key) == 0)
		{
			dup = ft_strdup(val);
			if (dup == NULL)
				return (perror("malloc"), 1); // error handling
			free(temp->val);
			temp->val = dup;
			return (0);
		}
		temp = temp->next;
	}
	temp = env_new_entry_kv(key, val);
	if (temp== NULL)
		return (perror("malloc"), 1); // eroro handling
	add_back_env_entry(&sh->env->head, &sh->env->end, temp);
	return (0);
}

int	ft_set_env(t_shell *sh, char *assign)
{
	t_env_entry	*temp;
	char		*dup;
	char		*delimiter;
	char		*val;

	delimiter = ft_strchr(assign, '=');
	if (delimiter)
	{
		*delimiter = '\0';
		val = delimiter + 1;
	}
	else
		val = NULL;
	temp = sh->env->head;
	while (temp)
	{
		if (ft_strcmp(temp->key, assign) == 0)
		{
			if(val)
			{
				dup = ft_strdup(val);
				if (dup == NULL)
					return (perror("malloc"), 1); // error handling
				free(temp->val);
				temp->val = dup;
			}
			else
			{
				free(temp->val);
				temp->val = NULL; //buggy
			}
			return (0);
		}
		temp = temp->next;
	}
	temp = env_new_entry_kv(assign, val);
	if (temp== NULL)
		return (1); // eroro handling
	add_back_env_entry(&sh->env->head, &sh->env->end, temp);
	if (delimiter)
		*delimiter = '=';
	return (0);
}
//env_unset(env, key)
//  Unlink and free the matching entry. Missing key is silent.

int	ft_unset_env(t_shell *sh, char *key)
{
	t_env_entry	*prev;
	t_env_entry	*curr;

	prev = sh->env->head;
	curr = prev->next;
	if (ft_strcmp(sh->env->head->key, key) == 0)
	{
		free_env_entry(prev);
		sh->env->head = curr;
		return (0);
	}
	while (curr)
	{
		if (ft_strcmp(curr->key, key) == 0)
		{
			prev->next = curr->next;
			free_env_entry(curr);
			return (0);
		}
		prev = curr;
		curr = curr->next;
	}
	return (0);
}
