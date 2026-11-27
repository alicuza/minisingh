#include "ast.h"

t_cmd	*new_cmd_node(t_shell *sh)
{
	t_cmd	*cmd;

	cmd = larena_alloc(&sh->arena, sizeof(t_cmd), _Alignof(t_cmd));
	cmd->words = NULL;
	cmd->words_tail = NULL;
	cmd->redirs = NULL;
	cmd->redirs_tail = NULL;
	cmd->next = NULL;
	return (cmd);
}

t_word	*new_word_node(t_shell *sh, char *text)
{
	t_word	*w;

	w = larena_alloc(&sh->arena, sizeof(t_word), _Alignof(t_word));
	w->text = text;
	w->next = NULL;
	return (w);
}

t_redir	*new_redir_node(t_shell *sh, t_redir_type type, char *word,
		bool expand_here_body)
{
	t_redir	*r;

	r = larena_alloc(&sh->arena, sizeof(t_redir), _Alignof(t_redir));
	r->word = word;
	r->filename = NULL;
	r->fd = -1;
	r->body = NULL;
	r->body_tail = NULL;
	r->next = NULL;
	r->type = type;
	r->expand_here_body = expand_here_body;
	return (r);
}

t_here_line	*new_here_node(t_shell *sh, char *text)
{
	t_here_line	*line;

	line = larena_alloc(&sh->arena, sizeof(t_here_line),
			_Alignof(t_here_line));
	line->text = text;
	line->next = NULL;
	return (line);
}
