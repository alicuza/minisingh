/* ------------------------------------------------------------------ */
/* echo — write arguments                                             */
/* ------------------------------------------------------------------ */

#include "builtin.h"

int builtin_echo(t_shell *sh, t_cmd *cmd)
{
    t_word  *words;
    (void)sh;
    int printnewline;
    printnewline = 1;
	if (!cmd->words->next)
		return (1);
    words = cmd->words->next;
    if (ft_strcmp(words->text, "-n") == 0)
    {
        words = words->next;
        printnewline = 0;
    }
    while (words)
    {
        ft_putstr_fd(words->text, STDOUT_FILENO);
        if (words->next)
            ft_putchar_fd(' ', STDOUT_FILENO);
        words = words->next;
    }
    if (printnewline)
        ft_putchar_fd('\n', STDOUT_FILENO);
    return (0);
}
//builtin_echo(sh, argv)
//  -n suppresses the newline. Arguments joined by spaces.
