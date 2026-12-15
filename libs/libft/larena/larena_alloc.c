#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../libft.h"
#include "larena.h"

static void	larena_oom(t_larena *a);

static inline size_t	larena_align(const char *base, size_t used,
	size_t align)
{
	uintptr_t	p;

	p = (uintptr_t)(base + used);
	p = (p + (align - 1)) & ~(uintptr_t)(align - 1);
	return ((size_t)(p - (uintptr_t)base));
}

static t_larena_seg	*larena_new_seg(t_larena *a, size_t need)
{
	t_larena_seg	*seg;
	size_t			cap;

	cap = a->seg_size;
	if (need > cap)
		cap = need;
	seg = malloc(sizeof(t_larena_seg) + cap);
	if (!seg)
		larena_oom(a);
	ft_memset(seg, 0, sizeof(t_larena_seg) + cap);
	seg->cap = cap;
	seg->used = 0;
	if (a->tail)
		a->tail->next = seg;
	else
		a->head = seg;
	a->tail = seg;
	return (seg);
}

static void	*larena_bump(t_larena_seg *seg, size_t size, size_t align)
{
	char	*buf;
	size_t	offset;

	buf = (char *)(seg + 1);
	offset = larena_align(buf, seg->used, align);
	if (offset + size > seg->cap)
		return (NULL);
	seg->used = offset + size;
	return (buf + offset);
}

void	*larena_alloc(t_larena *a, size_t size, size_t align)
{
	void	*ptr;

	if (size == 0)
		size = 1;
	ptr = NULL;
	if (a->tail)
		ptr = larena_bump(a->tail, size, align);
	if (ptr)
		return (ptr);
	return (larena_bump(larena_new_seg(a, size + align - 1), size, align));
}

static void	larena_oom(t_larena *a)
{
	int		err;

	err = errno;
	if (a->clean && a->env)
		a->clean(a->env);
	else
	{
		handle_status_msg((t_exit_data){"larena", NULL, strerror(err),
			EXIT_FAILURE});
		larena_free(a);
	}
	exit(EXIT_FAILURE);
}
