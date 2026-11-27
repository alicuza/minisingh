/* ------------------------------------------------------------------ */
/* child — fork and exec helpers                                      */
/* ------------------------------------------------------------------ */

exec_external(sh, argv)
  find_path, build_envp, execve. Exit 127 or 126 on failure.

run_child(e)
  Suggested with t_exec: wire e->prev/e->fd, signals_child, redirs,
  builtin with e->argv or exec with e->sh/e->argv.

fork_child(e)
  Fork; in the child call run_child(e).

spawn_stage(e, has_next)
  Pass e->fd only when there is a next stage.

pipe_advance(e, has_next)
  In the parent, close e->prev and e->fd[1]; keep e->fd[0] as e->prev.
