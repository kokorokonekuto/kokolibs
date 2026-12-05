#include <stdio.h>

#define TINY_STR_IMPL
#include "../tiny_str.h"

int main(void)
{
        struct tiny_str ts;

	/* note: this could be improved. not compatible with C++. */ 
	tiny_str_do_init(&ts);
	tiny_str_do_push(&ts, "hello", 5);
	fprintf(stdout, "%s\n", ts.ptr);
	tiny_str_do_free(&ts);
}
