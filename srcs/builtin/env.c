/* ------------------------------------------------------------------ */
/* env — print environment                                            */
/* ------------------------------------------------------------------ */

//  Print each entry of the environment array. No options or arguments.
#include "types.h"
#include "libft.h"

int	builtin_env(t_shell *sh)
{
	t_env_entry	*temp;

	temp = sh->env->head;
	while (temp)
	{

		if (temp->key && temp->val)
		{
			ft_putstr_fd(temp->key, STDOUT_FILENO);
			ft_putchar_fd('=', STDOUT_FILENO);
			ft_putendl_fd(temp->val, STDOUT_FILENO);
		}
		temp = temp->next;
	}
	return (0);
}
// promt seems to be buggy