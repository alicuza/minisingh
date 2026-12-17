#include "expand.h"

char	*expand_filename(t_shell *sh, char *word)
{
	char	**fields;
	size_t	field_count;

	fields = expand_word(sh, word, &field_count);
	if (field_count != 1)
		return (NULL);
	return (fields[0]);
}
