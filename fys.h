/* public domain */
#ifndef FYS_H
# define FYS_H

#include <stdint.h>
#include <stdlib.h>
#include <sys/random.h> /* This might not be very portable across other systems. */

#ifndef FYS_DATA_PTYPE
# define FYS_DATA_PTYPE     void
#endif

/* an implementation of Fisher Yates shuffling algorithm. */
void fys_do_shuffle(FYS_DATA_PTYPE **list, size_t nlen);

#ifdef FYS_IMPL
static void internal__fys_swap(FYS_DATA_PTYPE **left, FYS_DATA_PTYPE **right)
{
	FYS_DATA_PTYPE *t;

	t = *left;
	*left = *right;
	*right = t;
}

static uint64_t internal__fys_random(void)
{
	uint64_t r;

	r = 1;
	if (getrandom(&r, sizeof(size_t), GRND_NONBLOCK) == -1)
		abort();
	return (r);
}

/* Implementation of "Fast Random Integer Generation in an Interval" by Daniel Lemire.
   I've followed a few things (use of u128 (not portable)) from his blogpost, but aside
   from that, the algorithm just follows the published paper.
   https://arxiv.org/pdf/1805.10941
   https://lemire.me/blog/2019/06/06/nearly-divisionless-random-integer-generation-on-various-systems/
*/
static uint64_t internal__lemire_nearlydivisionless(uint64_t s)
{
	uint64_t x, l, t;

	__uint128_t m;

	/* Using arc4random() on glibc based systems seems more reasonable
	   than not, but there doesn't seem like any other reason to use
	   arc4random(), and I don't know about other systems.
	   https://sourceware.org/pipermail/libc-help/2022-June/006185.html */
	x = internal__fys_random();
	m = (__uint128_t)x * (__uint128_t)s;
	l = (uint64_t)m;
	if (l < s) {
		t = -s % s;
		while (l < t) {
			x = internal__fys_random();
			m = x*s;
			l = (uint64_t)m;
		}
	}

	return (m >> 64);
}

void fys_do_shuffle(FYS_DATA_PTYPE **list, size_t nlen)
{
	size_t i;
	uint64_t j;

	for (i = nlen-1; i>0 ; i--) {
	        j = internal__lemire_nearlydivisionless(i);
		internal__fys_swap(&list[i], &list[j]);
	}
}
#endif /* FYS_IMPL */

#endif
