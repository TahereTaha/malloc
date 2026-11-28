#include "ft_malloc.h"

#include <stddef.h>

static struct mem_block	*first_fit_mem_block(struct mem_zone **zone, size_t size)
{
	while (zone && zone->next)
	{
		struct mem_block	*node = zone->first_block;
		while (node)
		{
			if (node->free && node->size >= size)
				return (node);
			node = node->next;
		}
		zone = zone->next;
	}
	if (zone)

}

static void	*alloc_small(size_t size, struct mem_zone *zone)
{
	struct mem_block	*first = first_fit_mem_block(zone);
	
}

static void	*alloc_large(size_t size)
{
	(void)size;
	return (NULL);
}

void	*malloc(size_t size)
{
	if (size < MAX_TINY_SIZE)
		return (alloc_tiny(size, g_zones.tiny));
	else if (size < MAX_TINY_SIZE)
		return (alloc_small(size, g_zones.small));
	return (alloc_large(size));
}

