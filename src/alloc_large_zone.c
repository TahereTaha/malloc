#include "ft_malloc.h"

#include <sys/mman.h>
#include <stdlib.h>

struct mem_block	*alloc_large_zone(size_t size)
{
#ifdef BONUS_DEBUG_LOG
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
	if (debug_level && debug_level[0] == '2')
	{
		write(1, "allocating zone size ", 21);
		write(1, "large\n", 6);
	}
#endif
	size = (size + sizeof(struct mem_block) + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
	struct mem_block	*zone;
	zone	= mmap(NULL, \
			size, \
			PROT_READ | PROT_WRITE, \
			MAP_PRIVATE | MAP_ANONYMOUS, \
			-1, 0);
	if (zone == MAP_FAILED)
		return (NULL);
	short	first_bitf = BLOCK_BIT_HEADER_ZONE | ZONE_BIT_TYPE_LARGE;
	short	second_bitf = BLOCK_BIT_FREE;
	void	*next_zone = NULL;
	void	*next_block = (void *)zone + size;
	zone->next_block = (void *)((unsigned long)next_block | first_bitf);
	zone->extra = (void *)((unsigned long)next_zone | second_bitf);
	return (zone);
}
