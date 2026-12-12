/* ------------------------------------------------------------------ */
/* cd — change directory                                              */
/* ------------------------------------------------------------------ */

//builtin_cd(sh, argv)
//  One relative or absolute path to chdir. Report failures.
#include "builtin.h"
#include <stdio.h>
int	builtin_cd(char *path)
{
	if(chdir(path) == -1)
		return (printf("minishell: cd %s: No such file or directory", path), 1); // error handling
	return (0);
}
