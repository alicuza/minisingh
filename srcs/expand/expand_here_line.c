#include "expand.h"
#include "libft.h"

static void	scan_line(t_expand *e, char *line)
{
	char	*val;
	size_t	len;
	size_t	i;
	size_t	start;

	i = 0;
	while (line[i])
	{
		if (line[i] == '$')
		{
			val = expand_var(e->sh, line + i, &len);
			expand_span_add(e, val, ft_strlen(val));
			i += len;
		}
		else
		{
			start = i++;
			while (line[i] && line[i] != '$')
				i++;
			expand_span_add(e, line + start, i - start);
		}
	}
}

char	*expand_here_line(t_shell *sh, char *line, bool expand)
{
	t_expand	e;

	expand_init(&e, sh);
	if (!line)
		return (NULL);
	if (expand)
		scan_line(&e, line);
	else
		expand_span_add(&e, line, ft_strlen(line));
	return (expand_materialise(&e));
}
