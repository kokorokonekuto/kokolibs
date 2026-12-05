#include <stdio.h>

#define SLL_IMPL
#include "../sll.h"

int main(void)
{
        struct sll_node *sll;

        SLL_DO_INIT(sll);
	SLL_DO_PUSH_BACK(sll, "hello");
	SLL_DO_FREE(sll);
}
