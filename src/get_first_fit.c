#include "ft_malloc.h"

static struct mem_block	*get_first_fit_block(struct mem_block *zone, size_t size)
{
	enum zone_type	type = zone_type_range(size);
	
	struct mem_block	*block_node = zone;
	while (	(type == ZONE_TYPE_TINY && (void *)block_node < ZONE_LIMIT_TINY(zone)) || \
		(type == ZONE_TYPE_SMALL && (void *)block_node < ZONE_LIMIT_SMALL(zone)))
	{
		if (IS_BLOCK_FREE(block_node) && get_block_size(block_node) >= size)
			return (block_node);
		block_node = (void *)ALIGN_DOWN16(block_node->next_block);
	}
	return (NULL);
}

struct mem_block	*get_first_fit(size_t size)
{
	enum zone_type	type = zone_type_range(size);

	if (!g_zone)
	{
		if (type == ZONE_TYPE_TINY)
			g_zone = alloc_tiny_zone();
		else
			g_zone = alloc_small_zone();
		return (g_zone);
	}

	struct mem_block	*zone_node = g_zone;
	struct mem_block	*last_zone;
	while (zone_node)
	{
		if (get_zone_type(zone_node) == type)
		{
			struct mem_block	*free_block;
			free_block = get_first_fit_block(zone_node, size);
			if (free_block)
				return (free_block);
		}
		last_zone = zone_node;
		zone_node = (void *)ALIGN_DOWN16(zone_node->extra);
	}

	struct mem_block	*new_block;
	if (type == ZONE_TYPE_TINY)
		new_block = alloc_tiny_zone();
	else
		new_block = alloc_small_zone();
	last_zone->extra = (void *)((unsigned long)new_block | (unsigned long)last_zone->extra);

	return (new_block);
}
