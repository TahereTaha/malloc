#include "ft_malloc.h"

#include <sys/mman.h>
#include <stddef.h>
#include <stdlib.h>

#include "utils.h"

__attribute__ ((visibility ("default")))
void	free(void *ptr)
{
#ifdef BONUS
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
	if (debug_level && debug_level[0] == '1')
	{
		write(1, "free: ", 8);
		write(1, "request on: ", 12);
		ft_print_hex((unsigned long)ptr);
		write(1, "\n", 1);
	}
#endif
	if (!ptr)
		return ;
	struct mem_block	*block = get_block(ptr);
//	struct mem_block	*zone = get_zone(ptr);
//
//	//	free the zone
//	if (is_zone_clear(zone))
//	{
//		if (IS_ZONE_LARGE(zone))
//			munmap();
//	}

	block->extra = (void *)((unsigned long)block->extra | BLOCK_BIT_FREE);
}

