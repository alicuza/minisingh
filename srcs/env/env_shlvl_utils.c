#include <unistd.h>
#include "libft.h"
#include "utils.h"

static void	shlvl_warning(int lvl)
{
	ft_putstr_fd("minishell: warning: shell level (", STDOUT_FILENO);
	ft_putnbr_fd(lvl, STDOUT_FILENO);
	ft_putstr_fd(") too high, resetting to 1\n",STDOUT_FILENO);
}

char	*ft_shlvl(char *oldlvl)
{
	long	lvl;
	char	end;

	end = '\0';
	if (!oldlvl)
		return (ft_strdup("1"));
	lvl = ft_strtoi_as_long(oldlvl, &end);
	if (!is_integer(lvl, &end))
		return (ft_strdup("1"));
	if (lvl < 0)
		return (ft_strdup("0"));
	lvl++;
	if (lvl > 1000)
	{
		shlvl_warning(lvl);
		return (ft_strdup("1"));
	}
	return (ft_itoa((int)lvl));
}