#include "ft_malloc.h"

#include <stddef.h>

#include "libft_ext.h"

__attribute__ ((visibility ("default")))
void	*realloc(void *ptr, size_t size)
{
	void	*new_alloc = malloc(size);
	struct mem_block	*block = get_block(ptr);

	size_t	old_size = get_block_size(block);

	if (old_size < size)
		ft_memcpy(new_alloc, ptr, old_size);
	else
		ft_memcpy(new_alloc, ptr, size);
	free(ptr);
	return (new_alloc);
}
