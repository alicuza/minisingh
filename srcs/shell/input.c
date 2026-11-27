#include "utils.h"
#include "libft.h"
#include "get_next_line.h"
#include <stdio.h>
#include <readline/readline.h>
#include <unistd.h>

char	*read_line(char *prompt)
{
	char	*line;
	size_t	len;

	if (isatty(STDIN_FILENO))
		return (readline(prompt));
	line = get_next_line(STDIN_FILENO);
	if (!line)
		return (NULL);
	len = ft_strlen(line);
	if (len && line[len - 1] == '\n')
		line[len - 1] = '\0';
	return (line);
}
