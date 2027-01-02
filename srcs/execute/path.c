/* ------------------------------------------------------------------ */
/* path — resolve a command name                                      */
/* ------------------------------------------------------------------ */
#include "utils.h"
# include "libft.h"
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <stdio.h>
#include <sys/stat.h>
# include <errno.h>
#include "errors.h"

char	*find_exec_path(char *cmd_name, char *env_path, int *alloc_err)
{
	size_t	i;
	char	*sep;
	char	*exec_path;

	i = 0;
	while (1)
	{
		sep = ft_strchr(env_path + i, ':');
		if (sep && (*(sep + 1) == ':' || *(sep + 1) == '\0'|| sep == env_path))
			exec_path  = ft_strjoin("./", cmd_name);
		else if (sep)
			exec_path = ft_strnjoin_char(env_path + i,
				sep - (env_path + i), cmd_name, '/');
		else
			exec_path = ft_strjoin_char(env_path + i, cmd_name, '/');
		if (!exec_path)
			return (*alloc_err = 1, NULL);
		if (access(exec_path, F_OK) == 0)
			return (exec_path);
		free(exec_path);
		if (!sep)
			break ;
		i = sep - env_path + 1;
	}
	return (NULL);
}

int 	check_for_directory(char *cmd, int *status)
{
	struct stat st;

	if (stat(cmd, &st) == -1)
	{
		perror(cmd); // error handling
		*status = 126;
		return (1);
	}
	if (S_ISDIR(st.st_mode))
	{
		shell_error(NULL, cmd, "Is a directory");
		*status = 126;
		return (1);
	}
	return (0);
}
char	*validate_cmd_with_abs_path(char *cmd, int *status)
{
	if (check_for_directory(cmd,status))
		return (NULL);
	if (access(cmd, F_OK) != 0)
		return (shell_error(NULL,cmd, "command not found"), *status = 127, NULL);
	if (access(cmd, X_OK) != 0)
		return (shell_error(NULL,cmd, "Permission denied"), *status = 126, NULL);
	return (cmd);
}

char	*validate_cmd(char *cmd_name, char *env_path, int *status, int *alloc_err)
{
	char	*exec_path;

	exec_path = NULL;
	if (ft_strchr(cmd_name, '/'))
		return validate_cmd_with_abs_path(cmd_name, status);
	if (!env_path || !(*env_path))
	{
		exec_path = ft_strjoin("./", cmd_name);
		if (exec_path==NULL)
			*alloc_err=1;
	}
	else
		exec_path = find_exec_path(cmd_name, env_path, alloc_err);
	if (*alloc_err)
		return (perror("malloc"), NULL); // error handling
	if (exec_path == NULL)
		return (
			shell_error(NULL, cmd_name, "command not found"),
			*status = 127,
			NULL);
	if (check_for_directory(exec_path,status))
		return (free(exec_path), *status = 127, NULL);
	if (access(exec_path, X_OK) != 0)
		return (free(exec_path),
			shell_error(NULL, cmd_name, "Permission denied"),
			*status = 126,
			NULL);
	return (exec_path);
}
