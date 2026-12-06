#include "ft_malloc.h"

#include <sys/mman.h>

struct mem_block	*alloc_small_zone(void)
{
	write(1, "not implemented\n", 16);
	return (NULL);
	struct mem_block	*zone;
	zone	= mmap(NULL, \
			PAGE_SIZE * PAGE_LENGTH_ZONE_TINY, \
			PROT_READ | PROT_WRITE, \
			MAP_PRIVATE | MAP_ANONYMOUS, \
			-1, 0);
	if (zone == MAP_FAILED)
		return (NULL);
	short	first_bitf = BLOCK_BIT_HEADER_ZONE | ZONE_TYPE_TINY;
	short	second_bitf = BLOCK_BIT_FREE;
	void	*next_zone = NULL;
	void	*next_block = (void *)zone + PAGE_SIZE * PAGE_LENGTH_ZONE_TINY;
	zone->next_block = (void *)((unsigned long)next_block | first_bitf);
	zone->extra = (void *)((unsigned long)next_zone | second_bitf);
	return (zone);
}
