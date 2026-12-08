#include "ft_malloc.h"

#include <sys/mman.h>
#include <stddef.h>
#include <stdlib.h>

#include "utils.h"

__attribute__ ((visibility ("default")))
void	free(void *ptr)
{
#ifdef BONUS
	enter_mutex_alloc();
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
		return ;
	struct mem_block	*block = get_block(ptr);
	struct mem_block	*zone = get_zone(ptr);
	enum zone_type		type = get_zone_type(zone);

	block->extra = (void *)((unsigned long)block->extra | BLOCK_BIT_FREE);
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
#ifdef BONUS
	exit_mutex_alloc();
#endif
}

