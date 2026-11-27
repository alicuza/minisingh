#ifndef EXPAND_H
# define EXPAND_H

# include "types.h"

void	build_argv(t_exec *e);
char	*build_filename(t_shell *sh, char *word);
char	*expand_here_line(t_shell *sh, char *line, bool expand);

#endif
