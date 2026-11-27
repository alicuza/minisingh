/* ------------------------------------------------------------------ */
/* redir — install redirections                                       */
/* ------------------------------------------------------------------ */

redir_open(r)
  Open r->filename with flags for R_IN, R_OUT or R_APPEND.

apply_redirs(cmd, sh)
  Apply in order with dup2. Close file fds; leave heredoc r->fd open.
