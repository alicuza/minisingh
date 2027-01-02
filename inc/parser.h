#ifndef PARSER_H
# define PARSER_H

# include "types.h"

void			parse_init(t_parser *p, t_shell *sh, t_token *tok_list);
t_cmd			*parse_tokens(t_parser *p);
t_cmd			*parse_line(char *line, t_shell *sh);
t_ttype			parse_peek(t_parser *p);
void			parse_advance(t_parser *p);
char			*parse_consume(t_parser *p);
t_redir_type	classify_redir(t_ttype type);
bool			is_redir(t_ttype type);
t_cmd			*parse_pipeline(t_parser *p);
bool			here_read(t_cmd *cmd, t_shell *sh);
bool			here_prepare(t_cmd *cmd, t_shell *sh);
void			here_close_fds(t_cmd *cmd);

#endif
