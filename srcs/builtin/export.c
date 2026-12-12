/* ------------------------------------------------------------------ */
/* export — add or list entries                                       */
/* ------------------------------------------------------------------ */

#include "libft.h"
#include "builtin.h"
int is_valid_identifier(char *key)
{
  int i;

  if (!key || !key[0])
        return (0);
  i = 0;
  if (key && key[i] && (key[i] != '_' && !ft_isalpha(key[i])))
    return (0);
  i++;
  while(key && key[i])
  {
    if (key && key[i] && (key[i] != '_' && !ft_isalnum(key[i])))
      return (0);
    i++;
  }
  return (1);
}



//export_set(sh, arg, n)
//  Store the key/value pair parsed from arg in the environment.

//export_list(sh)
  //List entries when called with no arguments.

void builtin_export(t_shell *sh, t_cmd cmd)
{

}
//builtin_export(sh, argv)
  //Validate identifiers, then store pairs. No options.
//bash: export: `5': not a valid identifier