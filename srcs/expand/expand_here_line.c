#include "expand_internal.h"

static void	scan_line(t_text *b, char *line)
{
	char	*val;
	size_t	len;
	size_t	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '$')
		{
			val = expand_var(b->sh, line + i, &len);
			builder_puts(b, val);
			i += len;
		}
		else
		{
			builder_putc(b, line[i]);
			i++;
		}
	}
}

char	*expand_here_line(t_shell *sh, char *line, bool expand)
{
	t_text	b;

	builder_init(&b, sh);
	if (!line)
		return (NULL);
	if (expand)
		scan_line(&b, line);
	else
		builder_puts(&b, line);
	return (builder_take(&b));
}
