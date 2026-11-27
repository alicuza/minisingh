#ifndef LARENA_H
# define LARENA_H

# include <stddef.h>

/*
l = linked: a chain of segments; allocations never move and are returned
as stable pointers.

struct s_larena_seg:
    -> next: the next segment in the chain
    -> cap: the capacity of this segment's payload
    -> used: the bump offset inside the payload

struct s_larena:
    -> head: first segment
    -> tail: segment currently being bumped; always the last segment,
             because rewind trims everything after the marked segment
    -> seg_size: requested segment size
    -> clean: the project's fatal OOM hook (report + cleanup + exit)
    -> env: the context the hook needs (the shell)

A mark pins a bump position inside the current segment. Rewinding
restores that position and trims the segments added afterwards, so the
earlier segments are reused and a.tail is guaranteed to be last.

struct s_larena_mark:
    -> arena: the arena the mark belongs to
    -> segment: the segment that was current when the mark was taken
    -> used: the bump offset inside that segment at that moment

The implementation below is provisional: one malloc per allocation and
no-op rewind/reset. The segmented design above is the target shape.
*/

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
void			larena_oom(t_larena *a);
void			larena_trim(t_larena *a, t_larena_seg *keep);
t_larena_mark	larena_mark(t_larena *a);
void			larena_rewind(t_larena_mark mark);
void			larena_reset(t_larena *a);
void			larena_free(t_larena *a);
void			*larena_memcpy(t_larena *a, void *src, size_t size);
void			*larena_memset(t_larena *a, int c, size_t size);
char			*larena_strlcpy(t_larena *a, const char *src, size_t size);
char			*larena_itoa(t_larena *a, int n);

#endif
