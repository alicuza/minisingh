#include "expand.h"
#include "shell.h"
#include "errors.h"

char	*expand_filename(t_shell *sh, char *word)
{
	char	**fields;
	size_t	field_count;

	field_count = 0;
	fields = expand_word(sh, word, &field_count);
	if (field_count != 1)
		return (shell_error(NULL, word, "ambiguous redirect"),NULL);
	return (fields[0]);
}
