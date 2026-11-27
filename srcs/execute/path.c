/* ------------------------------------------------------------------ */
/* path — resolve a command name                                      */
/* ------------------------------------------------------------------ */

path_join(a, dir, name)
  Build "dir/name" into a and return it.

path_next_dir(sh, paths, i)
  Copy one colon-separated component of paths into sh->arena and advance i.

try_path_dir(sh, name, dir)
  Return the candidate only if executable.

find_path(sh, name)
  PATH left to right. Fail when PATH is unset.
