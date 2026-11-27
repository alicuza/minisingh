#include "signals.h"

void	consume_sigint(t_shell *sh)
{
	g_signal = 0;
	sh->status = 130;
}

void	on_sigint(int signum)
{
	g_signal = signum;
}

int	sig_rl_hook(void)
{
	if (g_signal == SIGINT)
	{
		rl_replace_line("", 0);
		rl_done = 1;
	}
	return (0);
}
