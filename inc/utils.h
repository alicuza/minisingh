#ifndef UTILS_H
# define UTILS_H

# include <stdbool.h>
# include <stddef.h>

bool	is_blank(char c);
bool	is_field_blank(char c);
bool	is_operator(char c);
bool	is_quote(char c);
bool	is_metachar(char c);
bool	word_has_quote(char *s);
bool	valid_name(char *s);
char	*strip_quotes(char *s);
char	*read_line(char *prompt);
int		ft_strcmp(const char *s1, const char *s2);
void	ft_close_fd(int *fd);
int		is_integer(long num, char *end);
long	ft_strtoi_as_long(char *str, char *end);
char	*ft_strjoin_char(char const *s1, char const *s2, char sep);
char	*ft_strnjoin_char(char *s1, size_t n, char *s2, char sep);

#endif
