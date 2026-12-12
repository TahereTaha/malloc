#include "ft_malloc.h"

#include <sys/mman.h>
#include <stdlib.h>

struct mem_block	*alloc_small_zone(void)
{
#ifdef BONUS_DEBUG_LOG
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
	if (debug_level && debug_level[0] == '2')
	{
		write(1, "allocating zone size ", 21);
		write(1, "small\n", 6);
	}
#endif
	struct mem_block	*zone;
	zone	= mmap(NULL, \
			PAGE_SIZE * PAGE_LENGTH_ZONE_SMALL, \
			PROT_READ | PROT_WRITE, \
			MAP_PRIVATE | MAP_ANONYMOUS, \
			-1, 0);
	if (zone == MAP_FAILED)
		return (NULL);
	short	first_bitf = BLOCK_BIT_HEADER_ZONE | ZONE_BIT_TYPE_SMALL;
	short	second_bitf = BLOCK_BIT_FREE;
	void	*next_zone = NULL;
	void	*next_block = (void *)zone + PAGE_SIZE * PAGE_LENGTH_ZONE_SMALL;
	zone->next_block = (void *)((unsigned long)next_block | first_bitf);
	zone->extra = (void *)((unsigned long)next_zone | second_bitf);
	return (zone);
}
