#ifndef SIGNALS_H
# define SIGNALS_H

# include <signal.h>
# include <stdio.h>
# include <readline/readline.h>
# include <unistd.h>
# include "types.h"

extern volatile sig_atomic_t	g_signal;

void	init_signals(void);
void	signals_child(void);
void	consume_sigint(t_shell *sh);
void	on_sigint(int signum);
int		sig_rl_hook(void);

#endif
