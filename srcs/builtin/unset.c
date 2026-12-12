/* ------------------------------------------------------------------ */
/* unset — remove entries                                             */
/* ------------------------------------------------------------------ */

#include "builtin.h"
#include "env.h"
#include "types.h"
//builtin_unset(sh, argv)
  //Validate identifiers, then remove keys. No options.

int builtin_unset(t_shell *sh, t_cmd *cmd)
{
  t_word *args;

  args = cmd->words->next;
  printf("cmd %s\n",args->text);
  while (args)
  {
    ft_unset_env(sh,args->text);
    args = args->next;
  }
  return (0);
}
