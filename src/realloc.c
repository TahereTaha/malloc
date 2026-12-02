#include "ft_malloc.h"

#include <stddef.h>

__attribute__ ((visibility ("default")))
void	*realloc(void *ptr, size_t size)
{
	free(ptr);
	return (malloc(size));
}

