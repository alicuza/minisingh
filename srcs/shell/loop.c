#include <stdio.h>
#include <stdlib.h>
#include <readline/history.h>
#include "shell.h"
#include "parser.h"
#include "utils.h"
#include "signals.h"
#include "libft.h"
#include "builtin.h"

# ifdef DEBUG
#  include "debug.h"
# endif

int 	count_cmds(t_cmd *cmd_list)
{
	t_cmd	*cmd;
	int		i;

	i = 0;
	cmd = cmd_list;
	while (cmd)
	{
		i++;
		cmd = cmd->next;
	}
	return (i);
}

int	execute_cmd(t_shell *sh,t_cmd *cmd_list)
{
	if (count_cmds(cmd_list) == 1)
	{
		if (cmd_list->words && is_builtin(cmd_list->words->text))
			return run_builtin(sh,cmd_list);
	}
	return (1);
}

int	run_line(t_shell *sh, char *line)
{
	t_cmd	*cmd_list;

	cmd_list = parse_line(line, sh);
	if (!cmd_list)
	{
		if (g_signal == SIGINT)
			consume_sigint(sh);
		return (sh->status);
	}
	#ifdef DEBUG
		print_ast(cmd_list, sh);
	#endif
	sh->status = execute_cmd(sh,cmd_list);
	here_close_fds(cmd_list);
	if (g_signal == SIGINT)
		consume_sigint(sh);
	return (sh->status);
}

int	shell_loop(t_shell *sh)
{
	char	*line;

	while (true)
	{
		line = read_line("minishell$ ");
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
		#ifdef DEBUG
		if(ft_strncmp(line,"exit",4)==0)
		{
			free(line);
			break ;
		}
		#endif
		free(line);
	}
	return (sh->status);
}
