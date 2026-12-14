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

void	*larena_alloc(t_larena *a, size_t size, size_t align)
{
	t_larena_seg	*seg;
	char			*buf;
	size_t			offset;

	if (size == 0)
		size = 1;
	seg = a->tail;
	if (seg)
	{
		buf = (char *)(seg + 1);
		offset = larena_align(buf, seg->used, align);
		if (offset + size <= seg->cap)
		{
			seg->used = offset + size;
			return (buf + offset);
		}
	}
	seg = larena_new_seg(a, size + align - 1);
	buf = (char *)(seg + 1);
	offset = larena_align(buf, 0, align);
	seg->used = offset + size;
	return (buf + offset);
}

static void	larena_oom(t_larena *a)
{
	void	(*clean)(void *);
	void	*env;
	int		err;
	int		hooked;

	clean = a->clean;
	env = a->env;
	err = errno;
	hooked = (clean && env);
	a->clean = NULL;
	a->env = NULL;
	if (hooked)
		clean(env);
	else
	{
		ft_putstr_fd("larena: ", STDERR_FILENO);
		ft_putstr_fd(strerror(err), STDERR_FILENO);
		ft_putchar_fd('\n', STDERR_FILENO);
		larena_free(a);
	}
	exit(EXIT_FAILURE);
}
