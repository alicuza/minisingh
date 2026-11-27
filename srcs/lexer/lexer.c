#include "lexer.h"
#include "utils.h"

void	lex_init(t_lexer *lx, char *line, t_larena *arena)
{
	lx->src = line;
	lx->i = 0;
	lx->status = LEX_NONE;
	lx->arena = arena;
	lx->head = NULL;
	lx->tail = NULL;
}

void	lex_end(t_lexer *lx)
{
	if (lx->head == NULL)
		lx->status = LEX_EMPTY;
	else
		lx->status = LEX_EOF;
}

t_token	*lex_line(t_lexer *lx)
{
	t_token	*tok;

	while (true)
	{
		while (is_blank(lx->src[lx->i]))
			lx->i++;
		if (!lx->src[lx->i])
		{
			lex_end(lx);
			return (lx->head);
		}
		if (is_operator(lx->src[lx->i]))
			tok = lex_operator(lx);
		else
			tok = lex_word(lx);
		if (lx->status != LEX_OK)
			return (lx->head);
		push_token(lx, tok);
	}
}

void	push_token(t_lexer *lx, t_token *tok)
{
	tok->next = NULL;
	if (lx->head == NULL)
		lx->head = tok;
	else
		lx->tail->next = tok;
	lx->tail = tok;
}
