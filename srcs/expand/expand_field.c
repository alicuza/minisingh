#include "expand.h"
#include "libft.h"
#include "utils.h"

void	expand_delimit_field(t_expand *e)
{
	if (!e->field_open)
		return ;
	expand_span_add(e, "\0", 1);
	e->field_open = false;
	e->field_count++;
}

void	expand_add_value(t_expand *e, char *val, bool unquoted)
{
	size_t	i;
	size_t	j;

	if (!unquoted)
		e->field_open = true;
	i = 0;
	while (val[i])
	{
		if (unquoted && is_field_blank(val[i]))
		{
			expand_delimit_field(e);
			i++;
		}
		else
		{
			j = i + 1;
			while (val[j] && !(unquoted && is_field_blank(val[j])))
				j++;
			e->field_open = true;
			expand_span_add(e, val + i, j - i);
			i = j;
		}
	}
}

void	expand_scan_span(t_expand *e, char *raw, size_t *idx, char quote)
{
	size_t	start;
	char	c;

	start = *idx;
	while (raw[*idx + 1])
	{
		c = raw[*idx + 1];
		if (quote == '\'' && c == '\'')
			break ;
		if (quote == '"' && (c == '"' || c == '$'))
			break ;
		if (!quote && (c == '$' || is_quote(c) || is_field_blank(c)))
			break ;
		(*idx)++;
	}
	e->field_open = true;
	expand_span_add(e, raw + start, *idx - start + 1);
}
