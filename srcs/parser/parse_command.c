#include "ast.h"
#include "parser.h"
#include "utils.h"

static t_redir	*parse_redirection(t_parser *p)
{
	t_ttype	op;
	char	*word;
	bool	expand_here_body;
	t_redir	*r;

	op = parse_peek(p);
	parse_advance(p);
	if (parse_peek(p) != T_WORD)
	{
		p->status = PARSE_ERR_SYNTAX;
		return (NULL);
	}
	word = parse_consume(p);
	expand_here_body = !word_has_quote(word);
	if (op == T_HEREDOC)
		word = strip_quotes(word);
	r = new_redir_node(p->sh, classify_redir(op), word, expand_here_body);
	p->status = PARSE_OK;
	return (r);
}

static t_cmd	*parse_simple_command(t_parser *p)
{
	t_cmd	*cmd;
	t_ttype	type;
	t_redir	*r;

	cmd = new_cmd_node(p->sh);
	while (true)
	{
		type = parse_peek(p);
		if (type == T_WORD)
		{
			push_word_node(cmd, new_word_node(p->sh, parse_consume(p)));
			continue ;
		}
		else if (!is_redir(type))
			break ;
		r = parse_redirection(p);
		if (p->status != PARSE_OK)
			return (NULL);
		push_redir_node(cmd, r);
	}
	p->status = PARSE_OK;
	if (!cmd->words && !cmd->redirs)
		p->status = PARSE_ERR_SYNTAX;
	return (cmd);
}

t_cmd	*parse_pipeline(t_parser *p)
{
	t_cmd	*cmd;

	while (true)
	{
		cmd = parse_simple_command(p);
		if (p->status != PARSE_OK)
			return (NULL);
		push_cmd_node(p, cmd);
		if (parse_peek(p) != T_PIPE)
			break ;
		parse_advance(p);
	}
	p->status = PARSE_OK;
	return (p->head);
}
