/* ------------------------------------------------------------------ */
/* dispatch — builtin lookup                                          */
/* ------------------------------------------------------------------ */

//One of echo, cd, pwd, export, unset, env, exit.
#include <stdlib.h>
#include "builtin.h"
#include "types.h"
#include "utils.h"

int is_builtin(char *cmd_name)
{
  return (ft_strcmp(cmd_name,"pwd") == 0
    || ft_strcmp(cmd_name, "env") == 0
    || ft_strcmp(cmd_name, "echo") == 0
    || ft_strcmp(cmd_name, "cd") == 0
    || ft_strcmp(cmd_name, "export") == 0
    || ft_strcmp(cmd_name, "unset") == 0
    || ft_strcmp(cmd_name, "exit") == 0
  );
}

int run_builtin(t_shell *sh,t_cmd *cmd)
{
  char *cmd_name;

  cmd_name = cmd->words->text;
  if (ft_strcmp(cmd_name,"pwd") == 0)
    return (builtin_pwd());
  else if (ft_strcmp(cmd_name, "echo") == 0)
    return builtin_echo(sh,cmd);
  else if (ft_strcmp(cmd_name, "cd") == 0)
  {
	if (!cmd->words->next)
		return (0);
    if (cmd->words->next && cmd->words->next->next == NULL)
      return (builtin_cd(sh, cmd->words->next->text));
    else
      return (ft_putendl_fd("minishell: cd: too many arguments", STDERR_FILENO), 1);
  }
  else if (ft_strcmp(cmd_name, "env") == 0)
    return builtin_env(sh);
  else if (ft_strcmp(cmd_name, "unset") == 0)
    return builtin_unset(sh, cmd);
  else if (ft_strcmp(cmd_name, "export") == 0)
    return builtin_export(sh, cmd);
  return (1);
}


//run_builtin(sh, cmd)
  //Dispatch on cmd->argv[0].
