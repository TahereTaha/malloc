#include "ft_malloc.h"

struct mem_block	*get_zone(void *ptr)
{
	struct mem_block	*block_node = get_block(ptr);
	while (!IS_BLOCK_ZONE_HEADER(block_node))
	{
		block_node = (void *)(ALIGN_DOWN16((unsigned long)block_node->extra));
	}
	return (block_node);
}

