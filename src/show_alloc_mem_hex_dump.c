#include "ft_malloc.h"
#include "utils.h"

#ifdef BONUS_HEX_DUMP

__attribute__ ((visibility ("default")))
void	show_alloc_mem_hex_dump_ptr(void *ptr)
{
	struct mem_block	*block = get_block(ptr);
	struct mem_block	*zone = block_get_zone(block);

	write(1, "memory at: ", 11);
	ft_print_hex((unsigned long)ptr);
	write(1, "\n", 1);
	write(1, "at block: ", 10);
	ft_print_hex((unsigned long)block);
	write(1, "\n", 1);
	write(1, "at zone: ", 9);
	ft_print_hex((unsigned long)zone);

	size_t			size = get_block_size(block);
	size_t	i = 0;
	char	*tmp_ptr = ptr;
	while (i < size)
	{
		if (i % 2 == 0)
			write(1, " ", 1);
		if (i % 16 == 0)
		{
			write(1, "\n", 1);
			ft_print_hex((unsigned long)&(tmp_ptr[i]));
			write(1, " ", 1);
		}
		ft_print_byte(tmp_ptr[i]);
		i++;
	}
	write(1, "\n", 1);
}

static void	show_alloc_mem_hex_dump_blocks(struct mem_block *zone)
{
	enum	zone_type	type = get_zone_type(zone);

	if (!IS_BLOCK_FREE(zone))
		show_alloc_mem_hex_dump_ptr(zone + 1);

	struct mem_block	*block_node = (void *)ALIGN_DOWN16(zone->next_block);
	while (	(type == ZONE_TYPE_TINY && (void *)block_node < ZONE_LIMIT_TINY(zone)) || \
		(type == ZONE_TYPE_SMALL && (void *)block_node < ZONE_LIMIT_SMALL(zone)))
	{
		if (!IS_BLOCK_FREE(block_node))
			show_alloc_mem_hex_dump_ptr(block_node + 1);
		block_node = (void  *)ALIGN_DOWN16(block_node->next_block);
	}
}

__attribute__ ((visibility ("default")))
void	show_alloc_mem_hex_dump(void)
{
# ifdef BONUS_THREADED
	enter_mutex_alloc();
# endif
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
		show_alloc_mem_hex_dump_blocks(zone_node);
		zone_node = (void *)ALIGN_DOWN16(zone_node->extra);
	}
# ifdef BONUS_THREADED
	exit_mutex_alloc();
# endif
}

#endif
