#ifndef EXPAND_H
# define EXPAND_H

# include "types.h"

typedef struct s_span
{
	char			*src;
	size_t			len;
	struct s_span	*next;
}	t_span;

typedef struct s_expand
{
	t_shell	*sh;
	size_t	field_count;
	bool	field_open;
	t_span	*head;
	t_span	*tail;
	size_t	total_len;
}	t_expand;

void	expand_init(t_expand *e, t_shell *sh);
void	expand_span_add(t_expand *e, char *src, size_t len);
char	*expand_materialise(t_expand *e);
char	**expand_split(t_expand *e, char *buf);
void	expand_delimit_field(t_expand *e);
void	expand_add_value(t_expand *e, char *val, bool unquoted);
void	expand_scan_span(t_expand *e, char *raw, size_t *idx, char quote);
char	*expand_var(t_shell *sh, char *src, size_t *len);
char	*expand_filename(t_shell *sh, char *word);
char	*expand_here_line(t_shell *sh, char *line, bool expand);
char	**expand_word(t_shell *sh, char *word, size_t *field_count);

#endif
