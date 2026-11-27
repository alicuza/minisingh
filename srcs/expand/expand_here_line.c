/* ------------------------------------------------------------------ */
/* expand_here_line — heredoc body line                               */
/* ------------------------------------------------------------------ */

expand_here_line(sh, line, expand)
  When expand: $VAR and $? only. Quotes stay literal. No splitting.
