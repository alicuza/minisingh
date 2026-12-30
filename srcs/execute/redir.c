/* ------------------------------------------------------------------ */
/* redir — install redirections                                       */
/* ------------------------------------------------------------------ */

#include "execute.h"
#include "types.h"
#include <fcntl.h>
#include "utils.h"
# include <fcntl.h>
#include <unistd.h>
#include "expand.h"
#include <stdlib.h>
#include <stdio.h>
/*redir_open(r)
  Open r->filename with flags for R_IN, R_OUT or R_APPEND.*/

/* Open and apply a redirection. */
/* Open and apply a redirection. */

int	redir_open(t_shell *sh, t_redir *redir)
{
	char	*filename;

	if (!redir || !redir->word)
		return (-1);
	if (redir->type == R_HEREDOC)
	{
		if (redir->fd == -1)
			return (-1);
		if (dup2(redir->fd, STDIN_FILENO) == -1)
			return (perror("dup2"), -1);
		return (0);
	}
	filename = expand_filename(sh, redir->word);
	if (!filename)
		return (-1);
	if (redir->type == R_OUT)
		redir->fd = open(filename,
				O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == R_IN)
		redir->fd = open(filename, O_RDONLY);
	else if (redir->type == R_APPEND)
		redir->fd = open(filename,
				O_WRONLY | O_CREAT | O_APPEND, 0644);
	free(filename);
	if (redir->fd == -1)
		return (perror(redir->word), -1);
	if (redir->type == R_IN)
	{
		if (dup2(redir->fd, STDIN_FILENO) == -1)
			return (perror("dup2"), ft_close_fd(&redir->fd), -1);
	}
	else
	{
		if (dup2(redir->fd, STDOUT_FILENO) == -1)
			return (perror("dup2"), ft_close_fd(&redir->fd), -1);
	}
	ft_close_fd(&redir->fd);
	return (0);
}

/* Apply all redirections in order. */

int	apply_redirs(t_shell *sh, t_cmd *cmd)
{
	t_redir	*tmp;

	if (!cmd)
		return (-1);
	tmp = cmd->redirs;
	while (tmp)
	{
		if (redir_open(sh, tmp) == -1)
			return (-1);
		tmp = tmp->next;
	}
	return (0);
}
/*

apply_redirs(cmd, sh)
  Apply in order with dup2. Close file fds; leave heredoc r->fd open.*/
