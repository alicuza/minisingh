/* ------------------------------------------------------------------ */
/* build_argv — expand words into argv                                */
/* ------------------------------------------------------------------ */

build_argv(e)
  Fill e->argv from e->cmd->words: $VAR, $?, quotes, splitting,
  quote removal. Array lives in e->sh->arena and ends with NULL.
