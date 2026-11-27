#include <stdlib.h>
#include "errors.h"
#include "shell.h"
#include "libft.h"

/* shell_error only prints: it never exits, frees, or changes shell status.
   warning is the same, with the "warning" context fixed.
   shell_exit is the single path that reports, cleans up and exits. */

void	shell_error(char *where, char *what, char *why)
{
	ft_putstr_fd("minishell", 2);
	if (where)
	{
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(where, 2);
	}
	if (what)
	{
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(what, 2);
	}
	if (why)
	{
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(why, 2);
	}
	ft_putchar_fd('\n', 2);
}

void	warning(char *msg)
{
	shell_error("warning", msg, NULL);
}

void	shell_exit(t_shell *sh, t_error *e)
{
	if (e->name || e->msg)
		shell_error(NULL, e->name, e->msg);
	cleanup_shell(sh);
	exit(e->status);
}

void	oom_exit(void *ptr)
{
	t_error	e;

	e.name = "malloc";
	e.msg = "cannot allocate memory";
	e.status = 1;
	shell_exit((t_shell *)ptr, &e);
}
