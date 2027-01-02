#ifndef ERRORS_H
# define ERRORS_H

# include "types.h"

void	shell_error(char *where, char *what, char *why);
void	warning(char *msg);
void    shlvl_warning(int lvl);
void	shell_exit(t_shell *sh, t_error *e);
void	oom_exit(void *ptr);

#endif
