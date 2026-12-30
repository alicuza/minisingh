/* ------------------------------------------------------------------ */
/* child — fork and exec helpers                                      */
/* ------------------------------------------------------------------ */
#include "types.h"
#include "execute.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <sys/stat.h>
#include "execute.h"
#include "env.h"
#include "builtin.h"
#include "signals.h"

void    free_mem(char **mem)
{
    int	i;

    i = 0;
    while (mem[i])
    {
        free(mem[i]);
        i++;
    }
    free(mem);

}
/* --- 1. Externe Programme ausführen --- */
void	exec_external(t_shell *sh, char **argv)
{
	char		*path;
	char		**envp;
    int			alloc_err;
	struct stat	st;

    alloc_err = 0;
	if (!argv || !argv[0] || argv[0][0] == '\0')
		exit(127);
	path = find_exec_path(argv[0],ft_get_env(sh->env,"PATH"),&alloc_err);
    // error handling of  allloc_Err
	if (!path)
	{
		ft_putstr_fd(argv[0], 2);
		ft_putendl_fd(": command not found", 2);
		exit(127);
	}
	if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
	{
		ft_putstr_fd(argv[0], 2);
		ft_putendl_fd(": Is a directory", 2);
		free(path);
		exit(126);
	}
	envp = get_envp(sh->env);
	execve(path, argv, envp);
	perror(argv[0]);
	free(path);
	free_mem(envp);
	if (errno == EACCES || errno == EISDIR)
		exit(126);
	exit(127);
}

/* --- 2. Kindprozess einrichten und starten --- */
void    run_child(t_exec *e)
{
	signals_child();
	if (e->prev != -1)
	{
		dup2(e->prev, STDIN_FILENO);
		close(e->prev);
	}
    if (e->has_next)
    {
        close(e->fd[0]);
        dup2(e->fd[1], STDOUT_FILENO);
        close(e->fd[1]);
    }
    if (apply_redirs(e->sh, e->cmd) < 0)
        exit(1); // own exit needed
    if (is_builtin(e->argv[0]))
        exit(run_builtin(e->sh, e->argv));
    exec_external(e->sh, e->argv);
}

/* --- 3. Fork ausführen --- */
pid_t   fork_child(t_exec *e)
{
    pid_t   pid;

    pid = fork();
    if (pid < 0)
    {
        perror("fork");
        return (-1);
    }
    if (pid == 0)
        run_child(e);
    return (pid);
}

/* --- 4. Pipeline-Stufe vorbereiten & forken --- */
pid_t   spawn_stage(t_exec *e, int has_next)
{
    e->has_next = has_next;
    if (has_next)
    {
        if (pipe(e->fd) < 0)
        {
            perror("pipe");
            return (-1);
        }
    }
    return (fork_child(e));
}

/* --- 5. Pipe im Elternprozess weiterschalten --- */
void    pipe_advance(t_exec *e, int has_next)
{
    if (e->prev != -1)
    {
        close(e->prev);
        e->prev = -1;
    }
    if (has_next)
    {
        close(e->fd[1]);
        e->prev = e->fd[0];
    }
}

/*exec_external(sh, argv)
  find_path, build_envp, execve. Exit 127 or 126 on failure.

run_child(e)
  Suggested with t_exec: wire e->prev/e->fd, signals_child, redirs,
  builtin with e->argv or exec with e->sh/e->argv.

fork_child(e)
  Fork; in the child call run_child(e).

spawn_stage(e, has_next)
  Pass e->fd only when there is a next stage.

pipe_advance(e, has_next)
  In the parent, close e->prev and e->fd[1]; keep e->fd[0] as e->prev.*/
