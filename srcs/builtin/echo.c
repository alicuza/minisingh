/* ------------------------------------------------------------------ */
/* echo — write arguments                                             */
/* ------------------------------------------------------------------ */

#include "builtin.h"

static int	newline_flag(char *str)
{
	size_t	i;

	if (ft_strncmp(str, "-n", 2) != 0)
		return (0);
	i = 2;
	while (str[i] == 'n')
		i++;
	if (str[i])
    	return (0);
	return (1);
}

int	builtin_echo(t_shell *sh, char **argv)
{
	int	newline;
    int	i;

	(void)sh;
	i = 1;
	newline = 1;
	while (argv[i] && newline_flag(argv[i]))
	{
		i++;
		newline = 0;
	}
	while (argv[i])
	{
		ft_putstr_fd(argv[i], STDOUT_FILENO);
		if (argv[i + 1])
			ft_putchar_fd(' ', STDOUT_FILENO);
		i++;
	}
	if (newline)
		ft_putchar_fd('\n', STDOUT_FILENO);
	return (0);
}
//builtin_echo(sh, argv)
//  -n suppresses the newline. Arguments joined by spaces.
