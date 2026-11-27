#include "../libft.h"
#include "larena.h"

void	larena_trim(t_larena *a, t_larena_seg *keep)
{
	(void)a;
	(void)keep;
}

t_larena_mark	larena_mark(t_larena *a)
{
	t_larena_mark	mark;

	mark.arena = a;
	mark.segment = NULL;
	mark.used = 0;
	return (mark);
}

void	larena_rewind(t_larena_mark mark)
{
	(void)mark;
}

void	larena_reset(t_larena *a)
{
	(void)a;
}
