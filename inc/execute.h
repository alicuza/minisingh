#ifndef EXECUTE_H
# define EXECUTE_H

# include "types.h"
# include <sys/types.h>

typedef struct	s_exec
{
	t_shell	*sh;        // Haupt-Struct der Shell (für env, exit_status, etc.)
	t_cmd	*cmd;       // Aktueller Befehl (für Redirections)
	char	**argv;     // Argument-Array des aktuellen Befehls
	int		prev;       // Lese-Ende der vorherigen Pipe (initial -1)
	int		fd[2];      // Aktuelle Pipe (fd[0] = read, fd[1] = write)
	int		has_next;   // 1, wenn noch ein Befehl nach der Pipe folgt, sonst 0
}	t_exec;


char	*validate_cmd(char *cmd, char *env_path, int *status, int *alloc_err);
char	*find_exec_path(char *cmd_name, char *env_path, int *alloc_err);
int		redir_open(t_shell *sh, t_redir *redir);
int		apply_redirs(t_shell *sh, t_cmd *cmd);

int     build_argv(t_exec *e, t_cmd *cmd);
int		run_pipeline(t_shell *sh, t_cmd *cmd);
int		wait_status_code(int status);
int		wait_children(int n, pid_t last);
int		run_parent_builtin(t_exec *e);
void	pipe_advance(t_exec *e, int has_next);
pid_t   spawn_stage(t_exec *e, int has_next);
pid_t	fork_child(t_exec *e);

#endif
