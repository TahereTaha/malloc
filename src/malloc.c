#include "ft_malloc.h"

#include <stddef.h>
#include <sys/mman.h>

static void	*alloc_tiny(size_t size)
{
	struct mem_block	*block = get_first_fit(size);
	
	size_t	block_size = get_block_size(block);
	if (block_size >= size + MIN_ALLOC_SIZE_TINY)
	{
		struct mem_block	*next_block;

		next_block = ((void *)block + sizeof(struct mem_block) + size);

		next_block->next_block = (void *)ALIGN_DOWN16(block->next_block);
		next_block->extra = (void *)(BLOCK_BIT_FREE | (unsigned long)block);

		block->next_block = (void *)(GET_1ST_BIT_FIELD(block) | (unsigned long)next_block);
		block->extra = (void *)((unsigned long)block->extra ^ BLOCK_BIT_FREE);
	}

	void	*data = block + 1;
	return (data);
}

__attribute__ ((visibility ("default")))
void	*malloc(size_t size)
{
	size = ALIGN_UP16(size);

	void	*allocation;

	enum zone_type	type = zone_type_range(size);

	switch (type)
	{
	case ZONE_TYPE_TINY: 
		allocation = alloc_tiny(size);
	case ZONE_TYPE_SMALL:
		write(1, "not implemented\n", 16);
		allocation = NULL;
	case ZONE_TYPE_LARGE:
		write(1, "not implemented\n", 16);
		allocation = NULL;
	default :
		allocation = NULL;
	}
	return (allocation);
}

