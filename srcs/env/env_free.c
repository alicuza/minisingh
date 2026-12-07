/* ------------------------------------------------------------------ */
/* env_free — shutdown cleanup                                        */
/* ------------------------------------------------------------------ */

#include "env.h"

#include <stdlib.h>
//  env_free(sh)
  //Free each key, value and node, then the container. Clear sh->env.
void	free_env(t_env *env)
{
	t_env_entry *temp;
  t_env_entry *cur;

  temp = env->head;
  while (temp)
  {
    cur = temp;
    temp = temp->next;
    free(cur->key);
    free(cur->val);
    free(cur);
  }
  free(env);
}
