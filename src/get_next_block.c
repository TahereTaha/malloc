#include "ft_malloc.h"

#include <stddef.h>

struct mem_block	*get_next_block(struct mem_block *block, enum zone_type type)
{
	struct mem_block	*zone = block_get_zone(block);
	if (type == ZONE_TYPE_LARGE)
		return (NULL);
	
	struct mem_block	*next = (void *)ALIGN_DOWN16((unsigned long)block->next_block);

	if (	(type == ZONE_TYPE_TINY && (void *)next >= ZONE_LIMIT_TINY(zone)) || \
		(type == ZONE_TYPE_SMALL && (void *)next >= ZONE_LIMIT_SMALL(zone)))
		return (NULL);
	return (next);
}
