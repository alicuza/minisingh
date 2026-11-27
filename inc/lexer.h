#ifndef LEXER_H
# define LEXER_H

# include "types.h"

void		lex_init(t_lexer *lx, char *line, t_larena *arena);
void		lex_end(t_lexer *lx);
t_token		*lex_line(t_lexer *lx);
void		push_token(t_lexer *lx, t_token *tok);
t_token		*lex_word(t_lexer *lx);
t_ttype		classify_operator(char *src, size_t i, size_t *len);
t_token		*lex_operator(t_lexer *lx);
t_token		*delimit_token(t_lexer *lx, t_ttype type, char *text);
size_t		word_len(t_lexer *lx);

#endif
