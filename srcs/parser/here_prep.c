#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "config.h"
#include "errors.h"
#include "expand.h"
#include "larena.h"
#include "libft.h"
#include "parser.h"
#include "utils.h"

static int	here_tmp_create(t_shell *sh, char *name, size_t size)
{
	static unsigned long	counter;
	char					*num;
	int						fd;
	int						attempt;

	attempt = 0;
	while (attempt < HEREDOC_TMP_MAX_ATTEMPTS)
	{
		counter++;
		num = larena_itoa(&sh->arena, (int)counter);
		ft_strlcpy(name, HEREDOC_TMP_PREFIX, size);
		ft_strlcat(name, num, size);
		fd = open(name, O_WRONLY | O_CREAT | O_EXCL, 0600);
		if (fd >= 0 || errno != EEXIST)
			return (fd);
		attempt++;
	}
	return (-1);
}

static bool	here_write_body(int fd, t_redir *r, t_shell *sh, char *name)
{
	t_here_line	*line;
	char		*text;
	int			err;

	line = r->body;
	err = 0;
	while (line)
	{
		text = expand_here_line(sh, line->text, r->expand_here_body);
		if (ft_write(fd, text, WT_STR) < 0
			|| ft_write(fd, "\n", WT_CHAR) < 0)
		{
			err = errno;
			break ;
		}
		line = line->next;
	}
	if (close(fd) < 0 && !err)
		err = errno;
	if (err)
	{
		unlink(name);
		shell_error("heredoc", name, strerror(err));
	}
	return (err == 0);
}

static bool	here_materialise(t_redir *r, t_shell *sh)
{
	char			*name;
	t_larena_mark	mark;
	int				fd;

	mark = larena_mark(&sh->arena);
	name = larena_alloc(&sh->arena, HEREDOC_NAME_MAX, 1);
	fd = here_tmp_create(sh, name, HEREDOC_NAME_MAX);
	if (fd < 0)
	{
		shell_error("heredoc", name, strerror(errno));
		return (false);
	}
	if (!here_write_body(fd, r, sh, name))
		return (false);
	fd = open(name, O_RDONLY);
	if (fd >= 0 && unlink(name) == 0)
	{
		r->fd = fd;
		larena_rewind(mark);
		return (true);
	}
	shell_error("heredoc", name, strerror(errno));
	ft_close_fd(&fd);
	unlink(name);
	return (false);
}

bool	here_prepare(t_cmd *cmd, t_shell *sh)
{
	t_cmd	*c;
	t_redir	*r;

	c = cmd;
	while (c)
	{
		r = c->redirs;
		while (r)
		{
			if (r->type == R_HEREDOC && !here_materialise(r, sh))
			{
				here_close_fds(cmd);
				return (false);
			}
			r = r->next;
		}
		c = c->next;
	}
	return (true);
}

void	here_close_fds(t_cmd *cmd)
{
	t_redir	*r;

	while (cmd)
	{
		r = cmd->redirs;
		while (r)
		{
			ft_close_fd(&r->fd);
			r = r->next;
		}
		cmd = cmd->next;
	}
}
