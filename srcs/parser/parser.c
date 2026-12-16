#include "libft.h"
#include "lexer.h"
#include "parser.h"
#include "errors.h"

void	parse_init(t_parser *p, t_shell *sh, t_token *tok_list)
{
	p->sh = sh;
	p->cur = tok_list;
	p->head = NULL;
	p->tail = NULL;
	p->status = PARSE_NONE;
}

t_cmd	*parse_tokens(t_parser *p)
{
	t_cmd	*cmd;
	char	*name;

	cmd = parse_pipeline(p);
	if (p->status == PARSE_ERR_SYNTAX || p->cur)
	{
		name = "newline";
		if (p->cur)
			name = p->cur->text;
		ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
		ft_putstr_fd(name, 2);
		ft_putendl_fd("'", 2);
		p->status = PARSE_ERR_SYNTAX;
		return (NULL);
	}
	p->status = PARSE_OK;
	return (cmd);
}

static bool	parse_heredocs(t_cmd *cmd, t_shell *sh)
{
	if (!here_read(cmd, sh))
	{
		sh->status = 130;
		return (false);
	}
	if (!here_prepare(cmd, sh))
	{
		sh->status = 1;
		return (false);
	}
	return (true);
}

t_cmd	*parse_line(char *line, t_shell *sh)
{
	t_lexer		lx;
	t_parser	p;
	t_token		*tok_list;
	t_cmd		*cmd;

	lex_init(&lx, line, &sh->arena);
	tok_list = lex_line(&lx);
	if (lx.status == LEX_ERR_QUOTE || lx.status == LEX_NONE)
	{
		shell_error(NULL, "syntax error", "unexpected end of file");
		sh->status = 2;
		return (NULL);
	}
	if (lx.status == LEX_EMPTY)
		return (NULL);
	parse_init(&p, sh, tok_list);
	cmd = parse_tokens(&p);
	if (p.status == PARSE_ERR_SYNTAX)
	{
		sh->status = 2;
		return (NULL);
	}
	if (!parse_heredocs(cmd, sh))
		return (NULL);
	return (cmd);
}
