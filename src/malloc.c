#include "ft_malloc.h"

#include <stddef.h>

static struct mem_block	*first_fit_mem_block(struct mem_zone **zone_ref, size_t size)
{
	struct mem_zone	*zone_node = *zone_ref;
	if (!zone_node)
	{
		*zone_ref = alloc_zone();
		if (!*zone_ref)
			return (NULL);
		return ((*zone_ref)->first_block);
	}
	struct mem_zone	*zone_last;
	while (zone_node)
	{
		struct mem_block	*block_node = zone_node->first_block;
		while (block_node)
		{
			if (block_node->free && block_node->size >= size)
				return (block_node);
			block_node = block_node->next;
		}
		zone_last = zone_node;
		zone_node = zone_node->next;
	}
	zone_last->next = alloc_zone();
	if (!zone_last->next)
		return (NULL);
	return (zone_last->next->first_block);
}

static void	*alloc_tiny(size_t size)
{
	//	find the first fit block.
	struct mem_block	*first = first_fit_mem_block(&g_zones.tiny, size);
	if (!first)
		return (NULL);

	//	try to split it.
	size_t	min_block_size = MIN_TINY_SIZE + sizeof(struct mem_block);
	if (first->size >= size + min_block_size)
	{
		struct mem_block	*second_half = (void *)first \
						       + size \
						       + sizeof(struct mem_block);
		second_half->prev = first;
		second_half->next = NULL;
		second_half->free = 1;
		second_half->data = second_half + 1;
		second_half->size = first->size - size - sizeof(struct mem_block);
		first->size = size;
		first->next = second_half;
	}
	first->free = 0;
	return (first->data);
}

static void	*alloc_small(size_t size)
{
	(void)size;
	return (NULL);
}

static void	*alloc_large(size_t size)
{
	(void)size;
	return (NULL);
}

void	*malloc(size_t size)
{
	if (size == 0)
		return (NULL);
	size = ALIGN_16(size);
	if (size < MAX_TINY_SIZE)
		return (alloc_tiny(size));
	else if (size < MAX_TINY_SIZE)
		return (alloc_small(size));
	return (alloc_large(size));
}

