/* ------------------------------------------------------------------ */
/* env_free — shutdown cleanup                                        */
/* ------------------------------------------------------------------ */

env_free(sh)
  Free each key, value and node, then the container. Clear sh->env.
