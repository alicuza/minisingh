#include <stdlib.h>
#include "larena.h"

int	larena_trim(t_larena *a, t_larena_seg *last)
{
	t_larena_seg	*seg;
	t_larena_seg	*trim;

	seg = a->head;
	while (seg && seg != last)
		seg = seg->next;
	if (last && !seg)
		return (0);
	trim = a->head;
	if (last)
	{
		trim = last->next;
		last->next = NULL;
	}
	else
		a->head = NULL;
	a->tail = last;
	while (trim)
	{
		seg = trim->next;
		free(trim);
		trim = seg;
	}
	return (1);
}

t_larena_mark	larena_mark(t_larena *a)
{
	t_larena_mark	mark;

	mark.arena = a;
	mark.segment = a->tail;
	mark.used = 0;
	if (a->tail)
		mark.used = a->tail->used;
	return (mark);
}

void	larena_rewind(t_larena_mark mark)
{
	if (!mark.segment)
	{
		larena_trim(mark.arena, NULL);
		return ;
	}
	if (!larena_trim(mark.arena, mark.segment))
		return ;
	mark.segment->used = mark.used;
}

void	larena_reset(t_larena *a)
{
	if (!a->head)
		return ;
	a->head->used = 0;
	larena_trim(a, a->head);
}
