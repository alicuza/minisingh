/* ------------------------------------------------------------------ */
/* cd — change directory                                              */
/* ------------------------------------------------------------------ */

//builtin_cd(sh, argv)
//  One relative or absolute path to chdir. Report failures.
#include "builtin.h"
#include "env.h"
#include "errors.h"
#include "string.h"

static int	cd_path(t_shell*sh, char *path)
{
	char	*oldpwd;
	char	*pwd;

	oldpwd = ft_get_env(sh->env, "PWD");
	if (chdir(path) == -1)
		return (shell_error("cd", path, "No such file or directory"), 1); // error handling
	if (oldpwd && ft_set_env_kv(sh, "OLDPWD", oldpwd) != 0)
		return (1);
	pwd = getcwd(NULL, 0);
	if (pwd == NULL)
		return (shell_error("cd", "getcwd", strerror(errno)), 1); //error handling oom or not
	if (ft_set_env_kv(sh, "PWD", pwd) != 0)
	{
		free(pwd);
		return (1);
	}
	free(pwd);
	return (0);
}

static int	cd_home(t_shell *sh)
{
	char *home;
	home = ft_get_env(sh->env, "HOME");
	if(home == NULL || *home == '\0')
		return (shell_error(NULL,"cd",
			"HOME not set"),1);
	return (cd_path(sh, home));
}

static int	cd_back(t_shell *sh)
{
	char	*oldpwd;
	int		ret;

	oldpwd = ft_get_env(sh->env, "OLDPWD");
	if (oldpwd == NULL)
		return (shell_error(NULL,"cd",
				"OLDPWD not set"), 1
				);
	if (*oldpwd == '\0')
		return (ft_putendl_fd("", STDOUT_FILENO), 0);
	ret = cd_path(sh, oldpwd);
	if (ret == 0)
		ft_putendl_fd(ft_get_env(sh->env, "PWD"), STDOUT_FILENO);
	return (ret);
}

int	builtin_cd(t_shell *sh, char **argv)
{
	if (!argv[1])
		return (cd_home(sh));
	if (!argv[2])
	{
		if (argv[1][0] == '\0')
			return (0);
		if (argv[1][0] == '-' && argv[1][1] == '\0')
			return (cd_back(sh));
		return (cd_path(sh, argv[1]));
	}
	else
		return (shell_error("cd", NULL, "too many arguments"), 1);
}
