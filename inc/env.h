#ifndef ENV_H
# define ENV_H
# include "types.h"

char        *ft_get_env(t_env *env, char *key);
int         ft_set_env(t_shell *sh, char *key, char *val);
int         env_count(t_env *env);
void        free_env(t_env *sh);
t_env_entry	*env_new_entry_kv(char *key, char *val);
t_env	*env_init(char **envp);
void	add_back_env_entry(t_env_entry **head, t_env_entry **end, t_env_entry *new);
void	builtin_env(t_shell *sh);
#endif