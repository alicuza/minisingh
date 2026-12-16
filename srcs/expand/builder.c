#include "expand_internal.h"
#include "larena.h"
#include "libft.h"

bool	is_field_blank(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

void	builder_init(t_text *b, t_shell *sh)
{
	b->sh = sh;
	b->text = NULL;
	b->len = 0;
}

void	builder_putc(t_text *b, char c)
{
	char	*next;

	next = larena_alloc(&b->sh->arena, b->len + 2, 1);
	if (b->text)
		ft_memcpy(next, b->text, b->len);
	next[b->len] = c;
	next[b->len + 1] = '\0';
	b->text = next;
	b->len++;
}

void	builder_puts(t_text *b, char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		builder_putc(b, s[i]);
		i++;
	}
}

char	*builder_take(t_text *b)
{
	char	*text;

	if (!b->text)
	{
		b->text = larena_alloc(&b->sh->arena, 1, 1);
		b->text[0] = '\0';
	}
	text = b->text;
	b->text = NULL;
	b->len = 0;
	return (text);
}
