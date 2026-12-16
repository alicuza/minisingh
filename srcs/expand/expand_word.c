#include "expand_internal.h"
#include "larena.h"
#include "libft.h"
#include "utils.h"

static void	word_putc(t_word_builder *b, char c)
{
	builder_putc(&b->buf, c);
	b->active = true;
}

static void	add_field(t_word_builder *b)
{
	char	**next;
	size_t	i;

	if (!b->active)
		return ;
	next = larena_alloc(&b->buf.sh->arena, (b->count + 2) * sizeof(char *),
			_Alignof(char *));
	i = 0;
	while (i < b->count)
	{
		next[i] = b->fields[i];
		i++;
	}
	next[b->count] = builder_take(&b->buf);
	next[b->count + 1] = NULL;
	b->fields = next;
	b->count++;
	b->active = false;
}

static size_t	append_dollar(t_word_builder *b, char *raw, size_t i,
	bool unquoted)
{
	char	*val;
	size_t	len;
	size_t	j;

	val = expand_var(b->buf.sh, raw + i, &len);
	if (!unquoted)
		b->active = true;
	j = 0;
	while (val[j])
	{
		if (unquoted && is_field_blank(val[j]))
			add_field(b);
		else
			word_putc(b, val[j]);
		j++;
	}
	return (i + len - 1);
}

static void	scan_word(t_word_builder *b, char *raw)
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
			b->active = true;
		}
		else if (raw[i] == '$' && quote != '\'')
			i = append_dollar(b, raw, i, !quote);
		else if (!quote && is_quote(raw[i]))
			quote = raw[i];
		else if (!quote && is_field_blank(raw[i]))
			add_field(b);
		else
			word_putc(b, raw[i]);
		i++;
	}
	add_field(b);
}

char	**expand_word(t_shell *sh, char *word, size_t *count)
{
	t_word_builder	b;

	builder_init(&b.buf, sh);
	b.fields = NULL;
	b.count = 0;
	b.active = false;
	if (word)
		scan_word(&b, word);
	*count = b.count;
	if (!b.fields)
	{
		b.fields = larena_alloc(&sh->arena, sizeof(char *), _Alignof(char *));
		b.fields[0] = NULL;
	}
	return (b.fields);
}
