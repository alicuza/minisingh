#include <stdlib.h>
#include "larena.h"

int	larena_trim(t_larena *a, t_larena_seg *keep)
{
	t_larena_seg	*seg;
	t_larena_seg	*dead;

	seg = a->head;
	while (seg && seg != keep)
		seg = seg->next;
	if (keep && !seg)
		return (0);
	dead = a->head;
	if (keep)
	{
		dead = keep->next;
		keep->next = NULL;
	}
	else
		a->head = NULL;
	a->tail = keep;
	while (dead)
	{
		seg = dead->next;
		free(dead);
		dead = seg;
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
