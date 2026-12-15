/* ------------------------------------------------------------------ */
/* cd — change directory                                              */
/* ------------------------------------------------------------------ */

//builtin_cd(sh, argv)
//  One relative or absolute path to chdir. Report failures.
#include "builtin.h"
#include "env.h"
#include <stdio.h>

int	builtin_cd(t_shell *sh, char *path)
{
	char *oldpwd;
	char *pwd;

	oldpwd= ft_get_env(sh->env, "PWD");

	if(chdir(path) == -1)
		return (printf("minishell: cd %s: No such file or directory", path), 1); // error handling
	if (oldpwd)
	{
		ft_set_env_kv(sh,"OLDPWD",oldpwd);
	}
	pwd = getcwd(NULL,0);
	if (pwd == NULL)
	{
		//error handling
		return (1);
	}
	ft_set_env_kv(sh,"PWD",pwd);
	free(pwd);
	return (0);
}
