#include "lexer.h"
#include "utils.h"

t_token	*lex_word(t_lexer *lx)
{
	size_t	len;
	char	*text;

	len = word_len(lx);
	if (lx->status != LEX_OK)
		return (NULL);
	text = larena_strlcpy(lx->arena, &lx->src[lx->i], len + 1);
	lx->i += len;
	return (delimit_token(lx, T_WORD, text));
}

t_ttype	classify_operator(char *src, size_t i, size_t *len)
{
	char	c;

	c = src[i];
	if ((c == '<' || c == '>') && src[i + 1] == c)
	{
		*len = 2;
		if (c == '<')
			return (T_HEREDOC);
		return (T_APPEND);
	}
	*len = 1;
	if (c == '<')
		return (T_IN);
	if (c == '>')
		return (T_OUT);
	return (T_PIPE);
}

t_token	*lex_operator(t_lexer *lx)
{
	t_ttype	type;
	size_t	start;
	size_t	len;
	char	*text;

	start = lx->i;
	type = classify_operator(lx->src, lx->i, &len);
	lx->i += len;
	text = larena_strlcpy(lx->arena, lx->src + start, len + 1);
	lx->status = LEX_OK;
	return (delimit_token(lx, type, text));
}

t_token	*delimit_token(t_lexer *lx, t_ttype type, char *text)
{
	t_token	*tok;

	tok = larena_alloc(lx->arena, sizeof(t_token), _Alignof(t_token));
	tok->type = type;
	tok->text = text;
	tok->next = NULL;
	return (tok);
}

size_t	word_len(t_lexer *lx)
{
	size_t	i;
	char	quote;

	i = lx->i;
	quote = 0;
	while (lx->src[i] && (quote || !is_metachar(lx->src[i])))
	{
		if (is_quote(lx->src[i]))
		{
			if (!quote)
				quote = lx->src[i];
			else if (quote == lx->src[i])
				quote = 0;
		}
		i++;
	}
	if (quote)
		lx->status = LEX_ERR_QUOTE;
	else
		lx->status = LEX_OK;
	return (i - lx->i);
}
