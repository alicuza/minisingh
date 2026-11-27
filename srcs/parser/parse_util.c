#include "parser.h"

t_ttype	parse_peek(t_parser *p)
{
	if (!p->cur)
		return (T_EOF);
	return (p->cur->type);
}

void	parse_advance(t_parser *p)
{
	if (p->cur)
		p->cur = p->cur->next;
}

char	*parse_consume(t_parser *p)
{
	char	*text;

	text = p->cur->text;
	parse_advance(p);
	return (text);
}

t_redir_type	classify_redir(t_ttype type)
{
	if (type == T_IN)
		return (R_IN);
	if (type == T_OUT)
		return (R_OUT);
	if (type == T_APPEND)
		return (R_APPEND);
	return (R_HEREDOC);
}

bool	is_redir(t_ttype type)
{
	return (type == T_IN || type == T_OUT || type == T_APPEND
		|| type == T_HEREDOC);
}
