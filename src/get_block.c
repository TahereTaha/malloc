#include "ft_malloc.h"

#include <stdlib.h>

struct mem_block	*get_block(void *ptr)
{
	return ((struct mem_block *)ptr - 1);
}

