#include <unistd.h>
#include "shell.h"
#include "errors.h"
#include "signals.h"
#include "config.h"
#include <stdlib.h>
#include "env.h"

extern char	**environ;

void	init_shell(t_shell *sh, char **envp)
{
	sh->arena = larena_init(ARENA_SEG_SIZE, oom_exit, sh);
	sh->env = env_init(envp);

	sh->status = 0;
	sh->is_interactive = isatty(STDIN_FILENO);
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	sh;
	(void) argc;
	(void) argv;

	init_shell(&sh, envp);
	if (sh.env == NULL)
		return (cleanup_shell(&sh), 1);
	init_signals();
	sh.status = shell_loop(&sh);
	cleanup_shell(&sh);
	return (sh.status);
}
