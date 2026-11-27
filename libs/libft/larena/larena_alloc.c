#include "../libft.h"
#include "larena.h"

void	*larena_alloc(t_larena *a, size_t size, size_t align)
{
	void	*ptr;

	(void)align;
	ptr = malloc(size);
	if (!ptr)
		larena_oom(a);
	return (ptr);
}

void	larena_oom(t_larena *a)
{
	if (a->clean && a->env)
		a->clean(a->env);
	exit(1);
}
