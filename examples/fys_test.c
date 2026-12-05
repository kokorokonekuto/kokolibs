#include <stdio.h>

/* #define FYS_DATA_PTYPE char */
#define FYS_IMPL
#include "../fys.h"

int main(void)
{
        char *arr[] = {"a", "b", "c", "d"};
	int i;

	fys_do_shuffle((void *)&arr[0], sizeof(arr)/sizeof(*arr));
	for (i = 0; i < sizeof(arr)/sizeof(*arr); i++)
		fprintf(stdout, "%s\n", arr[i]);

	/* fprintf(stdout, "%lu\n", lemire_nearlydivisionless(10)); */
}
