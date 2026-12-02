#include "ft_malloc.h"

#include <stddef.h>
#include <unistd.h>
#include <sys/mman.h>

#include "libft_ext.h"

struct mem_zone	*g_zone = NULL;

__attribute__ ((visibility ("default")))
struct mem_zone	*alloc_zone(void)
{

	struct mem_zone	*zone;
	zone	= mmap(NULL, \
			PAGE_SIZE * 1, \
			PROT_READ | PROT_WRITE, \
			MAP_PRIVATE | MAP_ANONYMOUS, \
			-1, 0);
	
	if (zone == MAP_FAILED)
		return (NULL);

	zone->next = NULL;
	zone->prev = NULL;
	zone->first_block = (struct mem_block *)(zone + 1);
	struct mem_block	*first_block = zone->first_block;
	first_block->next = NULL;
	first_block->prev = NULL;
	first_block->data = first_block + 1;
	first_block->size = PAGE_SIZE - sizeof(struct mem_zone) - sizeof(struct mem_block);
	first_block->free = 1;
	return (zone);
}


