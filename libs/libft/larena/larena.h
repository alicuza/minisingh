#ifndef LARENA_H
# define LARENA_H

# include <stddef.h>

typedef struct s_larena_seg
{
	struct s_larena_seg	*next;
	size_t				cap;
	size_t				used;
}	t_larena_seg;

typedef struct s_larena
{
	t_larena_seg	*head;
	t_larena_seg	*tail;
	size_t			seg_size;
	void			(*clean)(void *);
	void			*env;
}	t_larena;

typedef struct s_larena_mark
{
	t_larena		*arena;
	t_larena_seg	*segment;
	size_t			used;
}	t_larena_mark;

t_larena		larena_init(size_t seg_size, void (*clean)(void *), void *env);
void			*larena_alloc(t_larena *a, size_t size, size_t align);
int				larena_trim(t_larena *a, t_larena_seg *last);
t_larena_mark	larena_mark(t_larena *a);
void			larena_rewind(t_larena_mark mark);
void			larena_reset(t_larena *a);
void			larena_free(t_larena *a);
void			*larena_memcpy(t_larena *a, const void *src, size_t size);
void			*larena_memset(t_larena *a, int c, size_t size);
char			*larena_strlcpy(t_larena *a, const char *src, size_t size);
char			*larena_itoa(t_larena *a, int n);

#endif
