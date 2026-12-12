/* ------------------------------------------------------------------ */
/* env — print environment                                            */
/* ------------------------------------------------------------------ */

//  Print each entry of the environment array. No options or arguments.
#include "types.h"
#include <stdio.h>

int	builtin_env(t_shell *sh)
{
	t_env_entry *temp;

	temp = sh->env->head;
	while (temp)
	{
		printf("%s", temp->key);
		printf("=");
		printf("%s\n", temp->val);
		temp = temp->next;
	}
	return (0);
}
