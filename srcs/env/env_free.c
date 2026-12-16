/* ------------------------------------------------------------------ */
/* env_free — shutdown cleanup                                        */
/* ------------------------------------------------------------------ */

#include "env.h"

#include <stdlib.h>
//  env_free(sh)
  //Free each key, value and node, then the container. Clear sh->env.
void free_env_entry(t_env_entry *entry)
{
  free(entry->key);
  free(entry->val);
  free(entry);
  entry = NULL;
}

void	free_env(t_env *env)
{
	t_env_entry *temp;
  t_env_entry *cur;

  temp = env->head;
  while (temp)
  {
    cur = temp;
    temp = temp->next;
    free_env_entry(cur);
  }
  free(env);
}
