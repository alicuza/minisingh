/* ------------------------------------------------------------------ */
/* unset — remove entries                                             */
/* ------------------------------------------------------------------ */

#include "builtin.h"
#include "env.h"
#include "types.h"
//builtin_unset(sh, argv)
  //Validate identifiers, then remove keys. No options.

int builtin_unset(t_shell *sh, char **argv)
{
 int i;

  i = 1;
  while (argv[i])
  {
    ft_unset_env(sh, argv[i]);
   i++;
  }
  return (0);
}
