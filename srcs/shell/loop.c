#include <stdio.h>
#include <stdlib.h>
#include <readline/history.h>
#include "shell.h"
#include "parser.h"
#include "utils.h"
#include "signals.h"
#include "libft.h"
#include "builtin.h"
#include "env.h"
#include <sys/wait.h>
#include <stdio.h>
#include <errno.h>
#include "execute.h"

# ifdef DEBUG
#  include "debug.h"
# endif

int	run_single_builtin(t_shell *sh, char **argv, t_cmd *cmd)
{
	int fds_cpy[2];
	fds_cpy[0]=-1;
	fds_cpy[1]=-1;
	redir_open(sh, cmd->redirs);
	int ret = run_builtin(sh, argv);
	dup2(fds_cpy[0],0);
	dup2(fds_cpy[1],1);
	ft_close_fd(&fds_cpy[0]);
	ft_close_fd(&fds_cpy[1]);
	return (ret);
}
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

int	run_single_child(t_shell *sh, t_cmd *cmd_list,char **argv)
{
	int		status;
	pid_t	pid1;
	int		alloc_err;
	char	*env_path;
	char	*exe_path;

	status = 0;
	alloc_err = 0;
	pid1 = fork();
	if (pid1 == 0)
	{
		redir_open(sh, cmd_list->redirs);
		env_path = ft_get_env(sh->env, "PATH");
		exe_path = validate_cmd(argv[0], env_path, &status, &alloc_err);
		if (! exe_path)
			return (status);
		execve(exe_path, argv, get_envp(sh->env));
		free(argv);
		perror("execve");
		return(127);
	}
	else
	{
		wait(&status);
		if (WIFEXITED(status))
			return (WEXITSTATUS(status));
	}
	return (status);
}

/*int	execute_cmd(t_shell *sh,t_cmd *cmd_list)
{
	char **argv;

	int ret;
	ret = 0;
	if (count_cmds(cmd_list) == 1)
	{
		argv = get_argv(sh, cmd_list);
		if (is_builtin(argv[0]))
			ret = run_single_builtin(sh,argv,cmd_list);
		else
			ret= run_single_child(sh, cmd_list, argv);
		free(argv);
	}
	//else
	//	ret = execute_pipeline(sh, cmd_list);
	return (ret);
}*/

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
	sh->status = run_pipeline(sh,cmd_list);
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
		line = read_line("\033[1;32mmini$\033[0m ");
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
