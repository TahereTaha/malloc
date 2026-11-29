#include "ft_malloc.h"

#include <stddef.h>

void	*realloc(void *ptr, size_t size)
{
	free(ptr);
	return (malloc(size));
}

