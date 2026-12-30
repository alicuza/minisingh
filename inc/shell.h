#ifndef SHELL_H
# define SHELL_H

# include "types.h"

t_env	*env_init(char **envp);
void	init_shell(t_shell *sh, char **envp);
void	cleanup_shell(void *ptr);
int		run_line(t_shell *sh, char *line);
int		shell_loop(t_shell *sh);
//int		run_pipeline(t_cmd *cmd, t_shell *sh);
char	*ft_strndup(const char *s, size_t n);

#endif
