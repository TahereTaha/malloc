#include "ft_malloc.h"

#include <stddef.h>
#include <sys/mman.h>
#include <stdlib.h>

#include "utils.h"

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
	}
	block->extra = (void *)((unsigned long)block->extra ^ BLOCK_BIT_FREE);

	void	*data = block + 1;
	return (data);
}

static void	*alloc_small(size_t size)
{
	struct mem_block	*block = get_first_fit(size);
	
	size_t	block_size = get_block_size(block);
	if (block_size >= size + MIN_ALLOC_SIZE_SMALL)
	{
		struct mem_block	*next_block;

		next_block = ((void *)block + sizeof(struct mem_block) + size);

		next_block->next_block = (void *)ALIGN_DOWN16(block->next_block);
		next_block->extra = (void *)(BLOCK_BIT_FREE | (unsigned long)block);

		block->next_block = (void *)(GET_1ST_BIT_FIELD(block) | (unsigned long)next_block);
	}
	block->extra = (void *)((unsigned long)block->extra ^ BLOCK_BIT_FREE);

	void	*data = block + 1;
	return (data);
}

static void	*alloc_large(size_t size)
{
	struct mem_block	*zone = alloc_large_zone(size);
	struct mem_block	*last_zone = get_last_zone();
	if (!last_zone)
		g_zone = zone;
	else
		last_zone->extra = (void *)((unsigned long)zone | \
				(unsigned long)last_zone->extra);
	
	zone->extra = (void *)((unsigned long)zone->extra ^ BLOCK_BIT_FREE);
	void	*data = zone + 1;
	return (data);
}

__attribute__ ((visibility ("default")))
void	*malloc(size_t size)
{
#ifdef BONUS_THREADED
	enter_mutex_alloc();
#endif
#ifdef BONUS_DEBUG_LOG
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
	if (debug_level && (debug_level[0] == '1' || debug_level[0] == '2'))
	{
		write(1, "malloc: ", 8);
		write(1, "request of: ", 12);
		ft_print_dec(size);
		write(1, "\n", 1);
	}
#endif
	size = ALIGN_UP16(size);

	void	*allocation;

	enum zone_type	type = zone_type_range(size);

	switch (type)
	{
	case ZONE_TYPE_TINY: 
		allocation = alloc_tiny(size);
		break ;
	case ZONE_TYPE_SMALL:
		allocation = alloc_small(size);
		break ;
	case ZONE_TYPE_LARGE:
		allocation = alloc_large(size);
		break ;
	default :
		allocation = NULL;
		break ;
	}
#ifdef BONUS_DEBUG_LOG
	if (debug_level && (debug_level[0] == '1' || debug_level[0] == '2'))
	{
		write(1, "malloc: ", 8);
		write(1, "allocation at: ", 15);
		ft_print_hex((unsigned long)allocation);
		write(1, "\n", 1);
	}
#endif
#ifdef BONUS_HISTORY
	mem_history_add(ACTION_ALLOC, allocation);
#endif
#ifdef BONUS_THREADED
	exit_mutex_alloc();
#endif
	return (allocation);
}

