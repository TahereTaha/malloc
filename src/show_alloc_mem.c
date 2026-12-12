#include "ft_malloc.h"

#include <stddef.h>
#include <stdlib.h>

#include "utils.h"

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

#ifdef BONUS_DEBUG_LOG
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
#endif
	enum	zone_type	type = get_zone_type(zone);

	if (!IS_BLOCK_FREE(zone))
		size += print_block((void *)zone);

	struct mem_block	*block_node = (void *)ALIGN_DOWN16(zone->next_block);
	while (	(type == ZONE_TYPE_TINY && (void *)block_node < ZONE_LIMIT_TINY(zone)) || \
		(type == ZONE_TYPE_SMALL && (void *)block_node < ZONE_LIMIT_SMALL(zone)))
	{
		if (!IS_BLOCK_FREE(block_node))
			size += print_block(block_node);
#ifdef BONUS_DEBUG_LOG
		else if (debug_level && (debug_level[0] == '1' || debug_level[0] == '2'))
		{
			write(1, "free: ", 6);
			size += print_block(block_node);
		}
#endif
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
		enum zone_type type = get_zone_type(zone_node);
		if (type == ZONE_TYPE_TINY)
			write(1, "TINY", 4);
		else if (type == ZONE_TYPE_SMALL)
			write(1, "SMALL", 5);
		else
			write(1, "LARGE", 5);
		write(1, " : ", 3);
		ft_print_hex((unsigned long)zone_node);
		write(1, "\n", 1);
		size += print_blocks(zone_node);
		zone_node = (void *)ALIGN_DOWN16(zone_node->extra);
	}
	return (size);
}

__attribute__ ((visibility ("default")))
void	show_alloc_mem(void)
{
#ifdef BONUS_THREADED
	enter_mutex_alloc();
#endif
	size_t	size = 0;
	size += print_zones();
	write(1, "Total : ", 8);
	ft_print_dec(size);
	write(1, " bytes\n", 7);
#ifdef BONUS_THREADED
	exit_mutex_alloc();
#endif
}

