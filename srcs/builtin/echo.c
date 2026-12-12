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
    words = cmd->words->next;
    if(ft_strcmp(words->text,"-n")==0)
    {
        words = words->next;
        printnewline = 0;
    }
    while (words)
    {
        printf("%s",words->text);
        if (words->next)
            printf(" ");
        words = words->next;
    }
    if (printnewline)
        printf("\n");
    return (0);
}
//builtin_echo(sh, argv)
//  -n suppresses the newline. Arguments joined by spaces.
