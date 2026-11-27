#include "ast.h"

void	push_word_node(t_cmd *cmd, t_word *w)
{
	w->next = NULL;
	if (!cmd->words)
		cmd->words = w;
	else
		cmd->words_tail->next = w;
	cmd->words_tail = w;
}

void	push_redir_node(t_cmd *cmd, t_redir *r)
{
	r->next = NULL;
	if (!cmd->redirs)
		cmd->redirs = r;
	else
		cmd->redirs_tail->next = r;
	cmd->redirs_tail = r;
}

void	push_cmd_node(t_parser *p, t_cmd *cmd)
{
	cmd->next = NULL;
	if (!p->head)
		p->head = cmd;
	else
		p->tail->next = cmd;
	p->tail = cmd;
}

void	push_here_line_node(t_redir *r, t_here_line *line)
{
	line->next = NULL;
	if (!r->body)
		r->body = line;
	else
		r->body_tail->next = line;
	r->body_tail = line;
}

size_t	count_words_node(t_cmd *cmd)
{
	t_word	*w;
	size_t	n;

	n = 0;
	w = cmd->words;
	while (w)
	{
		n++;
		w = w->next;
	}
	return (n);
}
