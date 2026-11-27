#include <stdio.h>
#include <stdlib.h>
#include <readline/history.h>
#include "shell.h"
#include "parser.h"
#include "utils.h"
#include "signals.h"

# ifdef DEBUG
#  include "debug.h"
# endif

int	run_line(t_shell *sh, char *line)
{
	t_cmd	*cmd_list;

	cmd_list = parse_line(line, sh);
	if (cmd_list)
	{
#ifdef DEBUG
		print_ast(cmd_list, sh);
#endif
		sh->status = 0;
	}
	if (g_signal == SIGINT)
		consume_sigint(sh);
	return (sh->status);
}

int	shell_loop(t_shell *sh)
{
	char	*line;

	while (true)
	{
		line = read_line("minisingh$ ");
		if (g_signal == SIGINT)
		{
			consume_sigint(sh);
			free(line);
			continue ;
		}
		if (!line)
			break ;
		if (*line && sh->is_interactive)
			add_history(line);
		sh->status = run_line(sh, line);
		larena_reset(&sh->arena);
		free(line);
	}
	return (sh->status);
}
