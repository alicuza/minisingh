/* ------------------------------------------------------------------ */
/* export — add or list entries                                       */
/* ------------------------------------------------------------------ */

export_set(sh, arg, n)
  Store the key/value pair parsed from arg in the environment.

export_list(sh)
  List entries when called with no arguments.

builtin_export(sh, argv)
  Validate identifiers, then store pairs. No options.
