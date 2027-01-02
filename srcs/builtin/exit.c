/* ------------------------------------------------------------------ */
/* exit — leave the shell                                             */
/* ------------------------------------------------------------------ */

#include "shell.h"
#include "types.h"
#include "execute.h"
#include "libft.h"
#include "utils.h"
#include "errors.h"

#include <stdio.h>

int is_exit_arg_valid(char **argv)
{
	int		i;
	i = 0;
	if (argv[1][i] == '+' || argv[1][i] == '-')
		i++;
	if (!argv[1][i])
		return (0);
	while (argv[1][i] && ft_isdigit(argv[1][i]))
		i++;
	if (argv[1][i])
		return (0);
	return (1);
}
int	builtin_exit(t_shell *sh, char **argv)
{
	t_error	err;

	err.name = NULL;
	err.msg = NULL;
	err.status = sh->status;
	if (!argv[1])
	{
		free(argv);
		ft_putendl_fd("exit", 1);
		shell_exit(sh, &err);
	}
	if (is_exit_arg_valid(argv) == 0)
	{
		err.name = "exit";
		err.msg = "numeric argument required";
		err.status = 2;
		free(argv);
		ft_putendl_fd("exit", 1);
		shell_exit(sh, &err);
	}
	err.status = ft_atol(argv[1]) % 256;
	if (argv[2] == NULL)
	{
		free(argv);
		shell_exit(sh, &err);
	}
	ft_putendl_fd("exit", 1);
	return (shell_error("exit", "too many arguments", NULL), 1);
}
  /*No arg: exit with current status. More than one arg: report, stay.
  With one arg: check optional sign plus at least one digit with
  ft_issign/ft_isdigit. Invalid: report "numeric argument required",
  then shell_exit with status 2. Valid: shell_exit with ft_atoi modulo 256.
  For a silent exit, pass shell_exit a t_error with NULL name and msg.*/
