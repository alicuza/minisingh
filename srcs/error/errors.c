
#include <unistd.h>
#include <stdio.h>
#include "errors.h"
#include "libft.h"

int	put_error(const char *context, const char *subject, char *message)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	if (context)
	{
		ft_putstr_fd(context, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
	}
	if (subject)
	{
		ft_putstr_fd(subject, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
	}
	ft_putendl_fd(message, STDERR_FILENO);
	return (1);
}
void	shlvl_warning(int lvl)
{
	printf("minishell: warning: shell level (%d) too high, resetting to 1\n",
		lvl);
}
