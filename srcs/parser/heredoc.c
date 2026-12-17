#include <stdlib.h>
#include <unistd.h>
#include "ast.h"
#include "parser.h"
#include "utils.h"
#include "errors.h"
#include "signals.h"
#include "libft.h"

static bool	here_is_delim(t_redir *r, char *line)
{
	return (ft_strncmp(line, r->word, ft_strlen(r->word) + 1) == 0);
}

static bool	has_heredoc(t_cmd *cmd)
{
	t_redir	*r;

	r = cmd->redirs;
	while (r)
	{
		if (r->type == R_HEREDOC)
			return (true);
		r = r->next;
	}
	return (false);
}

static bool	here_input(t_redir *r, t_shell *sh)
{
	char	*line;
	char	*text;

	while (true)
	{
		line = read_line("> ");
		if (g_signal == SIGINT)
		{
			free(line);
			return (false);
		}
		if (!line)
		{
			warning("here-document delimited by end-of-file");
			return (true);
		}
		if (here_is_delim(r, line))
		{
			free(line);
			return (true);
		}
		text = larena_strlcpy(&sh->arena, line, ft_strlen(line) + 1);
		push_here_line_node(r, new_here_node(sh, text));
		free(line);
	}
}

bool	here_read(t_cmd *cmd, t_shell *sh)
{
	t_redir	*r;

	while (cmd)
	{
		if (has_heredoc(cmd))
		{
			r = cmd->redirs;
			while (r)
			{
				if (r->type == R_HEREDOC && !here_input(r, sh))
					return (false);
				r = r->next;
			}
		}
		cmd = cmd->next;
	}
	return (true);
}
