#include "ft_malloc.h"

#include <stddef.h>
#include <sys/mman.h>

#include "libft_ext.h"

void	*calloc(size_t nmemb, size_t size)
{
	void	*ptr;

	ptr = malloc(nmemb * size);
	if (ptr)
		ft_memset(ptr, 0, nmemb * size);
	return (ptr);
}

