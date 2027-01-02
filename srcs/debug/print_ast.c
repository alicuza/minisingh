#include <stdio.h>
#include <stdbool.h>
#include "shell.h"

static char	*redir_name(t_redir_type type)
{
	if (type == R_IN)
		return ("IN");
	if (type == R_OUT)
		return ("OUT");
	if (type == R_APPEND)
		return ("APPEND");
	return ("HEREDOC");
}

static void	print_words(t_word *w)
{
	if (!w)
	{
		printf("(none)\n");
		return ;
	}
	while (w)
	{
		printf("%s", w->text);
		if (w->next)
			printf(", ");
		w = w->next;
	}
	printf("\n");
}

static void	print_here(t_redir *r)
{
	t_here_line	*line;

	printf("HEREDOC(%s)[", r->word);
	line = r->body;
	while (line)
	{
		printf("%s", line->text);
		if (line->next)
			printf(" ");
		line = line->next;
	}
	printf("]<fd=%d>", r->fd);
}

static void	print_redirs(t_redir *r)
{
	bool	first;

	if (!r)
	{
		printf("(none)\n");
		return ;
	}
	first = true;
	while (r)
	{
		if (!first)
			printf(" ");
		if (r->type == R_HEREDOC)
			print_here(r);
		else
			printf("%s(%s)", redir_name(r->type), r->word);
		first = false;
		r = r->next;
	}
	printf("\n");
}

void	print_ast(t_cmd *cmd, t_shell *sh)
{
	size_t	i;

	(void)sh;
	i = 0;
	while (cmd)
	{
		printf("[%zu] cmd\n", i++);
		printf("    ├── words: ");
		print_words(cmd->words);
		if (cmd->next)
			printf("    ├── redirs: ");
		else
			printf("    └── redirs: ");
		print_redirs(cmd->redirs);
		cmd = cmd->next;
	}
}
