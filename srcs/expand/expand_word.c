#include "expand.h"
#include "larena.h"
#include "utils.h"

static size_t	expand_append(t_expand *e, char *raw, size_t idx, bool unquoted)
{
	char	*val;
	size_t	len;

	val = expand_var(e->sh, raw + idx, &len);
	expand_add_value(e, val, unquoted);
	return (idx + len - 1);
}

static void	scan_word(t_expand *e, char *raw)
{
	size_t	i;
	char	quote;

	i = 0;
	quote = 0;
	while (raw[i])
	{
		if (quote && raw[i] == quote)
		{
			quote = 0;
			e->field_open = true;
		}
		else if (raw[i] == '$' && quote != '\'')
			i = expand_append(e, raw, i, !quote);
		else if (!quote && is_quote(raw[i]))
			quote = raw[i];
		else if (!quote && is_field_blank(raw[i]))
			expand_delimit_field(e);
		else
			expand_scan_span(e, raw, &i, quote);
		i++;
	}
	expand_delimit_field(e);
}

char	**expand_word(t_shell *sh, char *word, size_t *field_count)
{
	t_expand	e;

	expand_init(&e, sh);
	if (word)
		scan_word(&e, word);
	*field_count = e.field_count;
	return (expand_split(&e, expand_materialise(&e)));
}
