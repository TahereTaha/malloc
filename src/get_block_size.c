#include "ft_malloc.h"

size_t			get_block_size(struct mem_block *block)
{
	return ((size_t)((void *)block->next_block - (void *)block) - sizeof(struct mem_block));
}
