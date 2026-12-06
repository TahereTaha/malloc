#include "ft_malloc.h"

#include <stddef.h>

#include "utils.h"

struct mem_block	*g_zone = NULL;

static size_t	print_block(struct mem_block *block)
{
	void	*data = block + 1;
	size_t	size = get_block_size(block);
	ft_print_hex((unsigned long)data);
	write(1, " - ", 3);
	ft_print_hex((unsigned long)data + size);
	write(1, " : ", 3);
	ft_print_dec(size);
	write(1, " bytes\n", 7);
	return (size);
}

static size_t	print_blocks(struct mem_block *zone)
{
	size_t	size = 0;

	if (!IS_BLOCK_FREE(zone))
		size += print_block((void *)zone);

	struct mem_block	*block_node = (void *)ALIGN_DOWN16(zone->next_block);
	while (block_node)
	{
		if (!IS_BLOCK_FREE(block_node))
			size += print_block(block_node);
		block_node = (void  *)ALIGN_DOWN16(block_node->next_block);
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
		zone_node = (void *)ALIGN_DOWN16(zone_node->extra);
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

