#include "signals.h"
#include "libft.h"

volatile sig_atomic_t	g_signal = 0;

static void	set_signal(int signum, void (*handler)(int))
{
	struct sigaction	act;

	ft_memset(&act, 0, sizeof(act));
	act.sa_handler = handler;
	if (sigemptyset(&act.sa_mask) == -1)
		return ;
	sigaction(signum, &act, NULL);
}

void	init_signals(void)
{
	if (!isatty(STDIN_FILENO))
	{
		set_signal(SIGINT, SIG_DFL);
		set_signal(SIGQUIT, SIG_DFL);
		return ;
	}
	set_signal(SIGINT, on_sigint);
	set_signal(SIGQUIT, SIG_IGN);
	rl_outstream = stderr;
	rl_event_hook = sig_rl_hook;
}

void	signals_child(void)
{
	set_signal(SIGINT, SIG_DFL);
	set_signal(SIGQUIT, SIG_DFL);
}
