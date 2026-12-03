#include "ft_malloc.h"

#include <sys/mman.h>
#include <stddef.h>

__attribute__ ((visibility ("default")))
void	free(void *ptr)
{
	(void)ptr;
	write(1, "not implemented\n", 16);
}

