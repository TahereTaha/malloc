#include "ft_malloc.h"

#include <stddef.h>

__attribute__ ((visibility ("default")))
void	*realloc(void *ptr, size_t size)
{
	(void)ptr;
	(void)size;
	write(1, "not implemented\n", 16);
	return (NULL);
}
