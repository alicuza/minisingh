#ifndef UTILS_H
# define UTILS_H

# include <stdbool.h>
# include <stddef.h>

bool	is_blank(char c);
bool	is_operator(char c);
bool	is_quote(char c);
bool	is_metachar(char c);
bool	word_has_quote(char *s);
bool	valid_name(char *s);
char	*strip_quotes(char *s);
char	*read_line(char *prompt);

#endif
