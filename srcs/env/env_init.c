/* ------------------------------------------------------------------ */
/* env_init — build the environment list                              */
/* ------------------------------------------------------------------ */


#include "shell.h"
#include "env.h"
#include "libft.h"



char *shell_level(char *oldlevel)
{
	int lvl;
	//char *lvlstr;
	if (!oldlevel)
		return (ft_strdup("1"));
	lvl = ft_atoi(oldlevel);
	lvl++;
	return (ft_itoa(lvl));
}
void	add_back_env_entry(t_env_entry **head, t_env_entry **end, t_env_entry *new)
{
	if (!head || !end || !new)
		return ;
	if (*head == NULL)
	{
		*head = new;
		*end = new;
	}
	else
	{
		(*end)->next = new;
		*end = new;
	}
}
//env_new_entry(src)
  //Split src at '='. Malloc the entry, key and value; valueless keys get "".
t_env_entry	*env_new_entry(char *src)
{
	t_env_entry	*new;
	char		*delimiter;

	new = malloc(sizeof(t_env_entry));
	if (new == NULL)
		return  (NULL);
	new->next = NULL;
	delimiter = ft_strchr(src,'=');
	new->key = ft_strndup(src, delimiter - src);
	if (new->key == NULL)
		return (free(new), NULL);
	new->val = ft_strdup(delimiter + 1);
	if (new->val == NULL)
		return (free(new->key), free(new), NULL);
	return (new);
}
t_env_entry	*env_new_entry_kv(char *key, char *val)
{
	t_env_entry	*new;

	new = malloc(sizeof(t_env_entry));
	if (new == NULL)
		return  (NULL);
	new->next = NULL;
	new->key = ft_strdup(key);
	if (new->key == NULL)
		return (free(new), NULL);
	new->val = ft_strdup(val);
	if (new->val == NULL)
		return (free(new->key), free(new), NULL);
	return (new);
}

t_env	*env_init(char **envp)
{
	t_env		*env;
	t_env_entry	*new;
	int			i;

	env = malloc(sizeof(t_env));
	if (env == NULL)
		return (NULL);
	env->head = NULL;
	env->end = NULL;
	i = 0;
	while (envp[i])
	{
		new = env_new_entry(envp[i]);
		if (new == NULL)
			return (free_env(env),NULL);
		add_back_env_entry(&env->head,&env->end,new);
		i++;
	}
	return (env);
}


//env_append(env, src, sh)
 // Append the entry built from src to the end of env's list. Oom on failure.
//
//env_init(sh, envp)
 // Copy each envp string in order. Add PATH only when missing (env -i case).
//  No other defaults.
