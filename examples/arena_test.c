#define _XOPEN_SOURCE    500
#include <stdio.h>
#include <string.h>

#define ARENA_IMPL
#include "../arena.h"

int main(void)
{
	struct arena a;
	int i;

	arena_do_init(&a);
	arena_do_alloc(&a, 10);

	for (i = 0; i < 10; i++)
		arena_do_put(&a, "hello");
        for (i = 0; i < 10; i++) {
		if (strcmp(arena_do_get(&a, i), "hello") != 0)
			abort();
	}

	/* note: if you don't reset the offset, arena_do_put() won't
	   be able to put values as the reserved size is already
	   exhausted, and arena_do_free_with() will try to free pointer
	   that was never heap allocated. */	  
	arena_do_reset(&a);
	for (i = 0; i < 10; i++)
		arena_do_put(&a, strdup("hello"));
	for (i = 0; i < 10; i++) {
		if (strcmp(arena_do_get(&a, i), "hello") != 0)
			abort();
	}

	arena_do_free_with(a.node, n, free(n->data));
}
