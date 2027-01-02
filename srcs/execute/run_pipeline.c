/* ------------------------------------------------------------------ */
/* run_pipeline — drive one pipeline                                  */
/* ------------------------------------------------------------------ */

#include "types.h"
#include "execute.h"
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include "builtin.h"
#include "execute.h"
# ifdef DEBUG
#  include "debug.h"
# endif
//count_stages(cmd)
  //Count commands linked through cmd->next.

int count_stage(t_cmd *cmd)
{
  int i;

  i = 0;
  while (cmd)
  {
    i++;
    cmd = cmd->next;
  }
  return (i);
}

//wait_status_code(status)
  //Exit code, or 128 plus signal number.

//wait_children(n, last)
  //Reap n children with waitpid; the child whose pid is last decides the status.

//run_parent_builtin(e)
  //One builtin in the parent, with fd 0 and 1 saved and restored.
 // Apply redirs with e->cmd/e->sh, run builtin with e->sh/e->argv.

//run_pipeline(cmd, sh)
  //Initialise the suggested t_exec with sh. print_ast in DEBUG builds.
  //Per stage: set e.cmd, build_argv(&e), then fork or run in parent.
  //One pipe at a time. Parent closes heredoc fds afterwards.


/* --- 1. Exit-Status oder Signal-Code berechnen --- */
int	wait_status_code(int status)
{
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}

/* --- 2. Alle Kindprozesse einsammeln & letzten Status merken --- */
int	wait_children(int n, pid_t last)
{
	int		i;
	int		status;
	int		last_status;
	pid_t	pid;

	i = 0;
	last_status = 0;
	while (i < n)
	{
		pid = waitpid(-1, &status, 0);
		if (pid > 0)
		{
			if (pid == last)
				last_status = wait_status_code(status);
			i++;
		}
	}
	return (last_status);
}

/* --- 3. Einzelnes Builtin direkt im Elternprozess ausführen --- */
int	run_parent_builtin(t_exec *e)
{
	int	saved_in;
	int	saved_out;
	int	ret;

	saved_in = dup(STDIN_FILENO);
	saved_out = dup(STDOUT_FILENO);
	if (saved_in < 0 || saved_out < 0)
		return (1);
	if (apply_redirs(e->sh, e->cmd) < 0)
	{
		dup2(saved_in, STDIN_FILENO);
		dup2(saved_out, STDOUT_FILENO);
		close(saved_in);
		close(saved_out);
		return (1);
	}
	ret = run_builtin(e->sh, e->argv);
	dup2(saved_in, STDIN_FILENO);
	dup2(saved_out, STDOUT_FILENO);
	close(saved_in);
	close(saved_out);
	return (ret);
}

/* --- 4. Hauptschleife der Pipeline --- */
int	run_pipeline(t_shell *sh, t_cmd *cmd)
{
	t_exec	e;
	pid_t	last_pid;
	int		count;
	int		has_next;

	e = (t_exec){.sh = sh, .prev = -1, .fd = {-1, -1}};
	#ifdef DEBUG
		print_ast(cmd,sh);
	#endif
	if (cmd && !(cmd->next) && build_argv(&e, cmd) == 0 && e.argv && is_builtin(e.argv[0]))
	{
		e.cmd = cmd;
		sh->status = run_parent_builtin(&e);
		//close_heredocs(cmd); // error handling
		free(e.argv);
		return (sh->status);
	}
	count = 0;
	last_pid = -1;
	while (cmd)
	{
		e.cmd = cmd;
		has_next = (cmd->next != NULL);
		build_argv(&e, cmd);
		last_pid = spawn_stage(&e, has_next);
		pipe_advance(&e, has_next);
		//close_heredocs(cmd);
		free(e.argv);
		count++;
		cmd = cmd->next;
	}
	sh->status = wait_children(count, last_pid);
	return (sh->status);
}
