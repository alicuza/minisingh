/* ------------------------------------------------------------------ */
/* here_prep — materialise heredocs                                   */
/* ------------------------------------------------------------------ */

here_prepare(cmd, sh)
  Create a temp file, write the body (expanded when required), then
  store its read fd in r->fd. No lseek, getpid or mkstemp.

here_close_fds(cmd)
  Close the parent's copies after the pipeline.
