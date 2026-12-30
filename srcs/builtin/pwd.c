/* ------------------------------------------------------------------ */
/* pwd — print cwd                                                    */
/* ------------------------------------------------------------------ */

//builtin_pwd(sh)
  //getcwd, print, free. No options.
#include "builtin.h"
#include "libft.h"
#include "errors.h"
#include <string.h>

int	builtin_pwd(void)
{
	char	*cwd;

	cwd = getcwd(NULL,0);
	if (cwd == NULL)
		return (shell_error("pwd", "getcwd", strerror(errno)),1); // error handling
	ft_putendl_fd(cwd, STDOUT_FILENO);
	free(cwd);
	return (0);
}
