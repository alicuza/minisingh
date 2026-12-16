#include "expand.h"

char	*build_filename(t_shell *sh, char *word)
{
	char	**fields;
	size_t	count;

	fields = expand_word(sh, word, &count);
	if (count != 1)
		return (NULL);
	return (fields[0]);
}
