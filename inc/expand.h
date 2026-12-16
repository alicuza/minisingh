#ifndef EXPAND_H
# define EXPAND_H

# include "types.h"

char	*build_filename(t_shell *sh, char *word);
char	*expand_here_line(t_shell *sh, char *line, bool expand);
char	**expand_word(t_shell *sh, char *word, size_t *count);

#endif
