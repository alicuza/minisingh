#include "../libft.h"
#include "larena.h"

t_larena	larena_init(size_t seg_size, void (*clean)(void *), void *env)
{
	t_larena	a;

	a.head = NULL;
	a.tail = NULL;
	a.seg_size = seg_size;
	a.clean = clean;
	a.env = env;
	return (a);
}

void	larena_free(t_larena *a)
{
	a->head = NULL;
	a->tail = NULL;
	a->seg_size = 0;
	a->clean = NULL;
	a->env = NULL;
}
