#include "ft_malloc.h"

#include <stddef.h>

struct mem_block	*get_prev_block(struct mem_block *block)
{
	if (IS_BLOCK_ZONE_HEADER(block))
		return (NULL);

	struct mem_block	*prev = (void *)ALIGN_DOWN16((unsigned long)block->extra);
	return (prev);
}
