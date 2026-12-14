/* larena unit tests — public-interface behaviour only.
   Built and run by `make test` (libft sanitizer build, ASan+UBSan). */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>
#include "larena.h"

static int	g_failures;
static int	g_checks;

#define CHECK(cond) do { \
	g_checks++; \
	if (!(cond)) { \
		g_failures++; \
		fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
	} \
} while (0)

/* Slice 1: bump allocation, absolute alignment, pointer stability
   across segment growth, and reset reusing the head segment. */
static void	test_alloc_align_and_reset_reuse(void)
{
	t_larena	a;
	char		*p1;
	void		*p8;
	void		*p16;
	int			i;

	a = larena_init(64, NULL, NULL);
	p1 = larena_alloc(&a, 4, 1);
	memcpy(p1, "abc", 4);
	p8 = larena_alloc(&a, 8, _Alignof(void *));
	CHECK((uintptr_t)p8 % _Alignof(void *) == 0);
	p16 = larena_alloc(&a, 16, 16);
	CHECK((uintptr_t)p16 % 16 == 0);
	CHECK(p8 != p1 && p16 != p8);
	for (i = 0; i < 100; i++)
		CHECK(larena_alloc(&a, 32, _Alignof(void *)) != NULL);
	CHECK(memcmp(p1, "abc", 4) == 0);
	larena_reset(&a);
	CHECK(larena_alloc(&a, 4, 1) == p1);
	larena_free(&a);
}

/* Slice 2: oversized requests get their own segment, zero-size
   allocations are distinct and writable, fresh memory starts zeroed. */
static void	test_alloc_oversized_zero_and_fresh_zero(void)
{
	t_larena		a;
	t_larena		b;
	unsigned char	*big;
	unsigned char	*fresh;
	char			*z1;
	char			*z2;
	size_t			i;
	int				all_zero;

	a = larena_init(64, NULL, NULL);
	big = larena_alloc(&a, 1000, _Alignof(void *));
	CHECK(big != NULL);
	CHECK((uintptr_t)big % _Alignof(void *) == 0);
	memset(big, 0xAB, 1000);
	z1 = larena_alloc(&a, 0, 1);
	z2 = larena_alloc(&a, 0, 1);
	CHECK(z1 != NULL && z2 != NULL && z1 != z2);
	z1[0] = 'x';
	z2[0] = 'y';
	CHECK(z1[0] == 'x' && z2[0] == 'y');
	CHECK(big[0] == 0xAB && big[999] == 0xAB);
	larena_free(&a);
	b = larena_init(64, NULL, NULL);
	fresh = larena_alloc(&b, 500, 1);
	all_zero = 1;
	for (i = 0; i < 500; i++)
	{
		if (fresh[i] != 0)
			all_zero = 0;
	}
	CHECK(all_zero);
	larena_free(&b);
}

/* Slice 3: rewind restores the marked bump position and reuses it;
   a stale mark (segment trimmed away) is a safe no-op that never
   dereferences freed memory; an empty-arena mark trims everything. */
static void	test_mark_rewind_and_stale(void)
{
	t_larena		a;
	t_larena		b;
	t_larena_mark	mark;
	t_larena_mark	inner;
	t_larena_mark	empty;
	void			*p1;
	void			*p2;
	void			*first;
	int				i;

	a = larena_init(64, NULL, NULL);
	p1 = larena_alloc(&a, 8, _Alignof(void *));
	mark = larena_mark(&a);
	p2 = larena_alloc(&a, 8, _Alignof(void *));
	memset(p2, 'Z', 8);
	larena_rewind(mark);
	CHECK(larena_alloc(&a, 8, _Alignof(void *)) == p2);
	inner = larena_mark(&a);
	for (i = 0; i < 50; i++)
		larena_alloc(&a, 32, _Alignof(void *));
	larena_rewind(mark);
	larena_rewind(inner);
	CHECK(larena_alloc(&a, 8, _Alignof(void *)) != NULL);
	larena_trim(&a, inner.segment);
	CHECK(larena_alloc(&a, 8, _Alignof(void *)) != NULL);
	CHECK(p1 != NULL);
	larena_free(&a);
	b = larena_init(64, NULL, NULL);
	empty = larena_mark(&b);
	first = larena_alloc(&b, 8, _Alignof(void *));
	memset(first, 0xFF, 8);
	for (i = 0; i < 50; i++)
		larena_alloc(&b, 32, _Alignof(void *));
	larena_rewind(empty);
	first = larena_alloc(&b, 8, 1);
	CHECK(((unsigned char *)first)[0] == 0);
	CHECK(((unsigned char *)first)[7] == 0);
	larena_free(&b);
}

/* Slice 4: arena-backed byte/string helpers and direct-fill itoa. */
static void	test_strings(void)
{
	t_larena		a;
	unsigned char	src[5];
	unsigned char	*dst;
	char			*s;
	char			*s0;

	a = larena_init(64, NULL, NULL);
	src[0] = 1;
	src[1] = 2;
	src[2] = 3;
	src[3] = 4;
	src[4] = 0;
	dst = larena_memcpy(&a, src, 5);
	CHECK(dst != NULL);
	CHECK((uintptr_t)dst % _Alignof(void *) == 0);
	if (dst)
		CHECK(memcmp(dst, src, 5) == 0);
	dst = larena_memset(&a, 'A', 6);
	CHECK(dst != NULL);
	if (dst)
		CHECK(memcmp(dst, "AAAAAA", 6) == 0);
	s = larena_strlcpy(&a, "hello world", 6);
	CHECK(s != NULL);
	if (s)
		CHECK(strcmp(s, "hello") == 0);
	s0 = larena_strlcpy(&a, "hello", 0);
	CHECK(s0 != NULL);
	if (s0)
		CHECK(s0[0] == '\0');
	CHECK(strcmp(larena_itoa(&a, 0), "0") == 0);
	CHECK(strcmp(larena_itoa(&a, 42), "42") == 0);
	CHECK(strcmp(larena_itoa(&a, -7), "-7") == 0);
	CHECK(strcmp(larena_itoa(&a, INT_MAX), "2147483647") == 0);
	CHECK(strcmp(larena_itoa(&a, INT_MIN), "-2147483648") == 0);
	larena_free(&a);
}

/* Slice 5: freeing twice is safe, and a freed arena can be
   re-initialised and reused. */
static void	test_free_idempotent(void)
{
	t_larena	a;
	char		*p;

	a = larena_init(64, NULL, NULL);
	(void)larena_alloc(&a, 128, _Alignof(void *));
	larena_free(&a);
	larena_free(&a);
	CHECK(a.head == NULL && a.tail == NULL);
	a = larena_init(64, NULL, NULL);
	p = larena_alloc(&a, 4, 1);
	CHECK(p != NULL);
	memcpy(p, "hey", 4);
	CHECK(memcmp(p, "hey", 4) == 0);
	larena_free(&a);
}

/* Slice 3b: marks in later segments rewind correctly while earlier
   segments stay chained (reset still finds the true head), and a
   stale rewind/trim leaves bump state and contents untouched. */
static void	test_mark_later_segment_and_stale_state(void)
{
	t_larena		a;
	t_larena_mark	mark2;
	t_larena_mark	mark1;
	t_larena_mark	inner;
	char			*p1;
	char			*seg2_first;
	char			*p_after;
	char			*probe;
	int				i;

	a = larena_init(64, NULL, NULL);
	p1 = larena_alloc(&a, 8, _Alignof(void *));
	memset(p1, 'A', 8);
	(void)larena_alloc(&a, 56, 1);
	seg2_first = larena_alloc(&a, 8, _Alignof(void *));
	mark2 = larena_mark(&a);
	p_after = larena_alloc(&a, 8, _Alignof(void *));
	for (i = 0; i < 50; i++)
		larena_alloc(&a, 32, _Alignof(void *));
	larena_rewind(mark2);
	CHECK(larena_alloc(&a, 8, _Alignof(void *)) == p_after);
	CHECK(memcmp(p1, "AAAAAAAA", 8) == 0);
	(void)seg2_first;
	larena_reset(&a);
	CHECK(larena_alloc(&a, 8, 1) == p1);
	memset(p1, 'A', 8);
	mark1 = larena_mark(&a);
	(void)larena_alloc(&a, 56, 1);
	(void)larena_alloc(&a, 8, _Alignof(void *));
	inner = larena_mark(&a);
	for (i = 0; i < 50; i++)
		larena_alloc(&a, 32, _Alignof(void *));
	larena_rewind(mark1);
	probe = larena_alloc(&a, 16, _Alignof(void *));
	memset(probe, 'S', 16);
	larena_rewind(inner);
	CHECK(larena_alloc(&a, 8, _Alignof(void *)) == probe + 16);
	CHECK(memcmp(probe, "SSSSSSSSSSSSSSSS", 16) == 0);
	larena_trim(&a, inner.segment);
	CHECK(larena_alloc(&a, 8, _Alignof(void *)) == probe + 24);
	larena_free(&a);
}

int	main(void)
{
	test_alloc_align_and_reset_reuse();
	test_alloc_oversized_zero_and_fresh_zero();
	test_mark_rewind_and_stale();
	test_mark_later_segment_and_stale_state();
	test_strings();
	test_free_idempotent();
	printf("larena_test: %d checks, %d failures\n", g_checks, g_failures);
	return (g_failures != 0);
}
