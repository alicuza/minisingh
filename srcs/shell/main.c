#include <unistd.h>
#include "shell.h"
#include "errors.h"
#include "signals.h"
#include "config.h"

extern char	**environ;

t_env	*env_init(t_shell *sh, char **envp)
{
	(void)sh;
	(void)envp;
	return (NULL);
}

void	init_shell(t_shell *sh, char **envp)
{
	sh->arena = larena_init(ARENA_SEG_SIZE, oom_exit, sh);
	sh->env = env_init(sh, envp);
	sh->status = 0;
	sh->is_interactive = isatty(STDIN_FILENO);
}

int	main(int argc, char **argv, char **envp)
{
	(void) argc;
	(void) argv;
	t_shell	sh;

	init_shell(&sh, envp);
	init_signals();
	sh.status = shell_loop(&sh);
	cleanup_shell(&sh);
	return (sh.status);
}
