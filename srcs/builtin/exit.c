/* ------------------------------------------------------------------ */
/* exit — leave the shell                                             */
/* ------------------------------------------------------------------ */

builtin_exit(sh, argv)
  No arg: exit with current status. More than one arg: report, stay.
  With one arg: check optional sign plus at least one digit with
  ft_issign/ft_isdigit. Invalid: report "numeric argument required",
  then shell_exit with status 2. Valid: shell_exit with ft_atoi modulo 256.
  For a silent exit, pass shell_exit a t_error with NULL name and msg.
