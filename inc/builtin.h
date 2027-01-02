#ifndef BUILTIN_H
# define BUILTIN_H

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <libft.h>
#include "types.h"
#include "utils.h"

int	builtin_pwd(void);
int	builtin_env(t_shell *sh);
int	builtin_cd(t_shell *sh, char **argv);
int	builtin_echo(t_shell *sh, char **argv);
int	builtin_unset(t_shell *sh, char **argv);
int	builtin_export(t_shell *sh, char **argv);
int builtin_exit(t_shell *sh, char **argv);
int	is_builtin(char *cmd_name);
int run_builtin(t_shell *sh,char **argv);


#endif
