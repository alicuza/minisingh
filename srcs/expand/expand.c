#include "expand.h"

void	expand_init(t_expand *e, t_shell *sh)
{
	e->sh = sh;
	e->field_count = 0;
	e->field_open = false;
	e->head = NULL;
	e->tail = NULL;
	e->total_len = 0;
}
