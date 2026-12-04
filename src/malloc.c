#include "ft_malloc.h"

#include <stddef.h>
#include <sys/mman.h>

__attribute__ ((visibility ("default")))
void	*malloc(size_t size)
{
	(void)size;
	write(1, "not implemented\n", 16);
	return (NULL);
}

