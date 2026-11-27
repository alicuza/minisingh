/* ------------------------------------------------------------------ */
/* dispatch — builtin lookup                                          */
/* ------------------------------------------------------------------ */

is_builtin(name)
  One of echo, cd, pwd, export, unset, env, exit.

run_builtin(sh, cmd)
  Dispatch on cmd->argv[0].
