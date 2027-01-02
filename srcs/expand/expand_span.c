#include "expand.h"
#include "larena.h"
#include "libft.h"

void	expand_span_add(t_expand *e, char *src, size_t len)
{
	t_span	*span;

	if (len == 0)
		return ;
	span = larena_alloc(&e->sh->arena, sizeof(t_span), _Alignof(t_span));
	span->src = src;
	span->len = len;
	span->next = NULL;
	if (e->tail)
		e->tail->next = span;
	else
		e->head = span;
	e->tail = span;
	e->total_len += len;
}

char	*expand_materialise(t_expand *e)
{
	char	*dst;
	t_span	*span;
	size_t	off;

	dst = larena_alloc(&e->sh->arena, e->total_len + 1, 1);
	off = 0;
	span = e->head;
	while (span)
	{
		ft_memcpy(dst + off, span->src, span->len);
		off += span->len;
		span = span->next;
	}
	dst[off] = '\0';
	return (dst);
}

char	**expand_split(t_expand *e, char *buf)
{
	char	**fields;
	size_t	i;
	size_t	off;

	fields = larena_alloc(&e->sh->arena, (e->field_count + 1) * sizeof(char *),
			_Alignof(char *));
	i = 0;
	off = 0;
	while (i < e->field_count)
	{
		fields[i++] = buf + off;
		while (buf[off])
			off++;
		off++;
	}
	fields[i] = NULL;
	return (fields);
}
