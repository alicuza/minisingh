/* ------------------------------------------------------------------ */
/* build_envp — array for execve                                      */
/* ------------------------------------------------------------------ */
#include "env.h"

int env_count(t_env *env)
{
  int count;
  t_env_entry *temp;

  temp = env->head;
  while (temp)
  {
    temp = temp->next;
    count++;
  }
  return (count);
}