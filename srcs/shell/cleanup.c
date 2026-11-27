#include <stdio.h>
#include <readline/readline.h>
#include "shell.h"
#include "get_next_line.h"

void	env_free(t_shell *sh)
{
	(void)sh;
}

void	cleanup_shell(void *ptr)
{
	t_shell	*sh;

	sh = (t_shell *)ptr;
	env_free(sh);
	rl_clear_history();
	larena_free(&sh->arena);
	get_next_line(-255);
}
