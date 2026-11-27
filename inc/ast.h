#ifndef AST_H
# define AST_H

# include "types.h"

t_cmd		*new_cmd_node(t_shell *sh);
t_word		*new_word_node(t_shell *sh, char *text);
t_redir		*new_redir_node(t_shell *sh, t_redir_type type, char *word,
				bool expand_here_body);
t_here_line	*new_here_node(t_shell *sh, char *text);
void		push_word_node(t_cmd *cmd, t_word *w);
void		push_redir_node(t_cmd *cmd, t_redir *r);
void		push_cmd_node(t_parser *p, t_cmd *cmd);
void		push_here_line_node(t_redir *r, t_here_line *line);
size_t		count_words_node(t_cmd *cmd);

#endif
