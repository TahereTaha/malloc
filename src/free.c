#include "ft_malloc.h"

#include <sys/mman.h>
#include <stddef.h>
#include <stdlib.h>

#include "utils.h"

#ifdef BONUS_DEFRAGMENT
static int	defragment_up(void *ptr)
{
	struct mem_block	*block = get_block(ptr);
	struct mem_block	*zone = block_get_zone(block);
	enum zone_type		type = get_zone_type(zone);
	
	struct mem_block	*next = get_next_block(block, type);
	
	if (!next)
		return (0);
	if (!IS_BLOCK_FREE(next))
		return (0);
	struct mem_block	*next_next = get_next_block(next, type);
	if (next_next)
		next_next->extra = (void *)(GET_2ND_BIT_FIELD(next_next) | (unsigned long)block);
	else
		next_next = GET_BLOCK_NEXT(next);
	block->next_block = (void *)(GET_1ST_BIT_FIELD(block) | (unsigned long)next_next);
	return (1);
}

static void	*defragment_down(void *ptr)
{
	struct mem_block	*block = get_block(ptr);
	
	struct mem_block	*prev = get_prev_block(block);
	if (!prev)
		return (NULL);
	if (!IS_BLOCK_FREE(prev))
		return (NULL);
	prev->next_block = (void *)(GET_1ST_BIT_FIELD(prev) | (unsigned long)GET_BLOCK_NEXT(block));
	return (prev + 1);
}
#endif

__attribute__ ((visibility ("default")))
void	free(void *ptr)
{
#ifdef BONUS_THREADED
	enter_mutex_alloc();
#endif
#ifdef BONUS_HISTORY
	mem_history_add(ACTION_DEALLOC, ptr);
#endif
#ifdef BONUS_DEBUG_LOG
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
	if (debug_level && debug_level[0] == '1')
	{
		write(1, "free: ", 6);
		write(1, "request on: ", 12);
		ft_print_hex((unsigned long)ptr);
		write(1, "\n", 1);
	}
#endif
	if (!ptr)
	{
#ifdef BONUS_THREADED
		exit_mutex_alloc();
#endif
		return ;
	}
	struct mem_block	*block = get_block(ptr);
	struct mem_block	*zone = get_zone(ptr);
	enum zone_type		type = get_zone_type(zone);

	block->extra = (void *)((unsigned long)block->extra | BLOCK_BIT_FREE);

#ifdef BONUS_DEFRAGMENT
	while (defragment_up(ptr));
	void	*tmp_ptr = ptr;
	while (tmp_ptr)
		tmp_ptr = defragment_down(tmp_ptr);
#endif

	//	unmap zones.
	if ((is_zone_clear(zone) && get_zone_count(type) > ZONE_BUFFER) || type == ZONE_TYPE_LARGE)
	{
		struct mem_block	*prev_zone = get_prev_zone(zone);

		if (prev_zone == NULL)
			g_zone = (void *)ALIGN_DOWN16((unsigned long)zone->extra);
		else
			prev_zone->extra = (void *)(GET_2ND_BIT_FIELD(prev_zone) \
						| ALIGN_DOWN16((unsigned long)zone->extra));
		
		if (IS_ZONE_LARGE(zone))
			munmap(zone, get_block_size(zone) + sizeof(struct mem_block));
		else if (IS_ZONE_SMALL(zone))
			munmap(zone, PAGE_LENGTH_ZONE_SMALL * PAGE_SIZE);
		else
			munmap(zone, PAGE_LENGTH_ZONE_TINY * PAGE_SIZE);
	}
#ifdef BONUS_THREADED
	exit_mutex_alloc();
#endif
}

