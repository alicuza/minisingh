/* ------------------------------------------------------------------ */
/* cd — change directory                                              */
/* ------------------------------------------------------------------ */

//builtin_cd(sh, argv)
//  One relative or absolute path to chdir. Report failures.
#include "builtin.h"
#include "env.h"
#include "errors.h"
#include "string.h"

int	builtin_cd(t_shell *sh, char *path)
{
	char	*oldpwd;
	char	*pwd;

	oldpwd = ft_get_env(sh->env, "PWD");
	if (chdir(path) == -1)
		return (put_error("cd",
				path,
				"No such file or directory")
			); // error handling
	if (oldpwd && ft_set_env_kv(sh, "OLDPWD", oldpwd) != 0)
		return (1);
	pwd = getcwd(NULL,0);
	if (pwd == NULL)
	{
		return (put_error("cd", "getcwd", strerror(errno))); //error handling
	}
	if (ft_set_env_kv(sh, "PWD", pwd) != 0)
	{
		free(pwd);
		return (1);
	}
	free(pwd);
	return (0);
}
