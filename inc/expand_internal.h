#ifndef EXPAND_INTERNAL_H
# define EXPAND_INTERNAL_H

# include "expand.h"

typedef struct s_text
{
	t_shell	*sh;
	char	*text;
	size_t	len;
}	t_text;

typedef struct s_word_builder
{
	t_text	buf;
	char	**fields;
	size_t	count;
	bool	active;
}	t_word_builder;

bool	is_field_blank(char c);
void	builder_init(t_text *b, t_shell *sh);
void	builder_putc(t_text *b, char c);
void	builder_puts(t_text *b, char *s);
char	*builder_take(t_text *b);
char	*expand_var(t_shell *sh, char *src, size_t *len);

#endif
