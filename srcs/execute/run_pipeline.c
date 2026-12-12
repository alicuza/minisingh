/* ------------------------------------------------------------------ */
/* run_pipeline — drive one pipeline                                  */
/* ------------------------------------------------------------------ */

#include "types.h"
//count_stages(cmd)
  //Count commands linked through cmd->next.

int count_stage(t_cmd *cmd)
{
  int i;

  i = 0;
  while (cmd)
  {
    i++;
    cmd = cmd->next;
  }
  return (i);

}

//wait_status_code(status)
  //Exit code, or 128 plus signal number.

//wait_children(n, last)
  //Reap n children with waitpid; the child whose pid is last decides the status.

//run_parent_builtin(e)
  //One builtin in the parent, with fd 0 and 1 saved and restored.
 // Apply redirs with e->cmd/e->sh, run builtin with e->sh/e->argv.

//run_pipeline(cmd, sh)
  //Initialise the suggested t_exec with sh. print_ast in DEBUG builds.
  //Per stage: set e.cmd, build_argv(&e), then fork or run in parent.
  //One pipe at a time. Parent closes heredoc fds afterwards.
