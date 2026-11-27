/* ------------------------------------------------------------------ */
/* build_envp — array for execve                                      */
/* ------------------------------------------------------------------ */

env_count(env)
  Count entries in env's list.

build_envp(sh, env)
  Build a NULL-terminated "key=value" array in sh->arena. Temporary.
