#include "ft_malloc.h"

#include <stddef.h>

#include "utils.h"

struct mem_block	*g_zone = NULL;

static size_t	print_block(struct mem_block *block)
{
	struct	mem_block	*next;
	if (IS_BLOCK_ZONE_HEADER(block))
		next = (void *)ALIGN_DOWN16(block->prev);
	else
		next = (void *)ALIGN_DOWN16(block->next);
	void	*data = block + 1;
	size_t	size = (size_t)((void *)next - data);
	ft_print_hex((unsigned long)data);
	write(1, " - ", 3);
	ft_print_hex((unsigned long)data + size);
	write(1, " : ", 3);
	ft_print_dec(size);
	write(1, " bytes\n", 7);
	return (size);
}

static size_t	print_blocks(struct mem_block *block)
{
	size_t	size = 0;

	size += print_block(block);

	if (!IS_BLOCK_FREE(block))
	{
		size += print_block(block);
	}

	struct mem_block	*next = (void *)ALIGN_DOWN16(block->prev);
	struct mem_block	*block_node = next;
	while (block_node)
	{
		size += print_block(block_node);
		block_node = (void  *)ALIGN_DOWN16(block_node->next);
	}
	return (size);
}

static size_t	print_zones(void)
{
	size_t	size = 0;
	struct mem_block	*zone_node = g_zone;
	while (zone_node)
	{
		size += print_blocks(zone_node);
		zone_node = (void *)ALIGN_DOWN16(zone_node->next);
	}
	return (size);
}

__attribute__ ((visibility ("default")))
void	show_alloc_mem(void)
{
	size_t	size = 0;
	size += print_zones();
	write(1, "Total : ", 8);
	ft_print_dec(size);
	write(1, " bytes\n", 7);
}

