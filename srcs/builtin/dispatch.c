/* ------------------------------------------------------------------ */
/* dispatch — builtin lookup                                          */
/* ------------------------------------------------------------------ */

//One of echo, cd, pwd, export, unset, env, exit.
#include "builtin.h"
#include "types.h"
#include "utils.h"
#include "errors.h"

int	is_builtin(char *cmd_name)
{
	return (ft_strcmp(cmd_name,"pwd") == 0
		|| ft_strcmp(cmd_name, "env") == 0
		|| ft_strcmp(cmd_name, "echo") == 0
		|| ft_strcmp(cmd_name, "cd") == 0
		|| ft_strcmp(cmd_name, "export") == 0
		|| ft_strcmp(cmd_name, "unset") == 0
		|| ft_strcmp(cmd_name, "exit") == 0);
}

int	run_builtin(t_shell *sh, char **argv)
{
	char	*cmd_name;
	int		ac;

	ac = 0;
	while (argv[ac])
		ac++;
	cmd_name = argv[0];
	if (ft_strcmp(cmd_name, "pwd") == 0)
		return (builtin_pwd());
	else if (ft_strcmp(cmd_name, "echo") == 0)
		return builtin_echo(sh,argv);
	else if (ft_strcmp(cmd_name, "cd") == 0)
	{
		if (!argv[1])
			return (0); // cd home not sure
		if (ac == 2)
			return (builtin_cd(sh, argv[1]));
		else
			return (shell_error("cd", NULL, "too many arguments"),1);
	}
	else if (ft_strcmp(cmd_name, "env") == 0)
		return builtin_env(sh);
	else if (ft_strcmp(cmd_name, "unset") == 0)
		return builtin_unset(sh, argv);
	else if (ft_strcmp(cmd_name, "export") == 0)
		return builtin_export(sh, argv);
	else if (ft_strcmp(cmd_name, "exit") == 0)
		return builtin_exit(sh, argv);
	return (1);
}


//run_builtin(sh, cmd)
  //Dispatch on cmd->argv[0].
