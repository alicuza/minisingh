#include <stdio.h>
#include <readline/readline.h>
#include "shell.h"
#include "env.h"
#include "get_next_line.h"

void	cleanup_shell(void *ptr)
{
	t_shell	*sh;

	sh = (t_shell *)ptr;
	free_env(sh->env);
	rl_clear_history();
	larena_free(&sh->arena);
	get_next_line(-255);
}
