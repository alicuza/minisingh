/*build_argv(e)
  Iterate over e->cmd->words in order. For each raw word, call
  expand_word(e->sh, word->text, &count) and append every returned field
  to e->argv. Omit zero-field words and preserve empty fields. The array
  lives in e->sh->arena and ends with NULL.*/

#include "types.h"
#include "expand.h"
#include <stdio.h>
#include "libft.h"
#include "execute.h"

static size_t 	count_cmdwords(t_word *word_list)
{
	t_word	*words;
	size_t	i;

	i = 0;
	words = word_list;
	while (words)
	{
		i++;
		words = words->next;
	}
	return (i);
}

static char	**newbuff(char **buff, size_t  count, size_t *size)
{
	char	**new_argv;
	size_t	j;

	*size *= 2;
	new_argv = malloc(sizeof(char *) * (*size + 1));
	if (!new_argv)
		return (NULL);
	j = 0;
	while (j < count)
	{
		new_argv[j] = buff[j];
		j++;
	}
	return (new_argv);
}

static char	**append_fields(
	char **argv, char **fields,
    size_t *count, size_t *capacity)
{
	char	**tmp;
	size_t	i;

	i = 0;
	while (fields[i])
	{
		if (*count == *capacity)
		{
			tmp = newbuff(argv, *count, capacity);
			if (!tmp)
				return (NULL);
			free(argv);
			argv = tmp;
		}
		argv[(*count)++] = fields[i++];
	}
	return (argv);
}

int	build_argv(t_exec *e, t_cmd *cmd)
{
	char	**argv;
	char	**fields;
	size_t	count;
	size_t	capacity;
	size_t	i;
	t_word	*tmp;

	count = 0;
	capacity = count_cmdwords(cmd->words) * 2;
	if(capacity == 0)
		return (e->argv=NULL, 0);
	argv = malloc(sizeof(char *) * (capacity + 1));
	if (!argv)
		return (perror("malloc"), 1); // error handling
	tmp = cmd->words;
	while (tmp)
	{
		fields = expand_word(e->sh, tmp->text, &i);
		if (!fields)
			return (free(argv), perror("malloc"), 1); // eror handling
		argv = append_fields(argv, fields, &count, &capacity);
		if (!argv)
			return (perror("malloc"),1);
		tmp = tmp->next;
	}
	argv[count] = NULL;
	e->argv = argv;
	return (0);
}
