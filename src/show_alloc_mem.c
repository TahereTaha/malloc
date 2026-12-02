#include "ft_malloc.h"

#include <stddef.h>

#include "utils.h"

static size_t	print_block(struct mem_block *block)
{
	ft_print_hex((unsigned long)block->data);
	write(1, " - ", 3);
	ft_print_hex((unsigned long)block->data + block->size);
	write(1, " : ", 3);
	ft_print_dec(block->size);
	write(1, " bytes\n", 7);
	return (block->size);
}

static size_t	print_blocks(struct mem_block *node)
{
	size_t	size = 0;
	while (node)
	{
		if (!node->free)
			size += print_block(node);
		else
		{
			write(1, "free\t", 5);
			print_block(node);
		}
		node = node->next;
	}
	return (size);
}

static size_t	print_zone(struct mem_zone *zone)
{
	if (!zone)
		return (0);
	enum zone_type	type = zone->type;
	size_t	size = 0;
	while (zone)
	{
		type = zone->type;
		if (type == TINY)
			write(1, "TINY", 4);
		else if (type == SMALL)
			write(1, "SMALL", 5);
		else
			write(1, "LARGE", 5);
		write(1, " : ", 3);
		ft_print_hex((unsigned long)zone);
		write(1, "\n", 1);
		size += print_blocks(zone->first_block);
		zone = zone->next;
	}
	return (size);
}

//static void	memory_metadata(void)
//{
//	struct mem_zone	*zone_node = g_zone;
//	while (zone_node)
//	{
//		//	write about the data on the zone
//		write(1, "\nzone: ", 7);
//		ft_print_hex((unsigned long)zone_node);
//		write(1, "\n", 1);
//		write(1, "\tnext: ", 7);
//		ft_print_hex((unsigned long)zone_node->next);
//		write(1, "\n", 1);
//		write(1, "\tprev: ", 7);
//		ft_print_hex((unsigned long)zone_node->prev);
//		write(1, "\n", 1);
//		write(1, "\ttype: ", 7);
//		ft_print_hex((unsigned long)zone_node->type);
//		write(1, "\n", 1);
//		write(1, "\tfblk: ", 7);
//		ft_print_hex((unsigned long)zone_node->first_block);
//		write(1, "\n\n", 2);
//
//		struct mem_block	*block_node = zone_node->first_block;
//	
//		while (block_node)
//		{
//		write(1, "\tblock: ", 8);
//		ft_print_hex((unsigned long)block_node);
//		write(1, "\n", 1);
//		write(1, "\t\tnext: ", 8);
//		ft_print_hex((unsigned long)block_node->next);
//		write(1, "\n", 1);
//		write(1, "\t\tprev: ", 8);
//		ft_print_hex((unsigned long)block_node->prev);
//		write(1, "\n", 1);
//		write(1, "\t\tdata: ", 8);
//		ft_print_hex((unsigned long)block_node->data);
//		write(1, "\n", 1);
//		write(1, "\t\tsize: ", 8);
//		ft_print_hex((unsigned long)block_node->size);
//		write(1, "\n", 1);
//		write(1, "\t\tfree: ", 8);
//		ft_print_hex((unsigned long)block_node->free);
//		write(1, "\n\n", 2);
//		block_node = block_node->next;
//		}
//		zone_node = zone_node->next;
//	}
//}

__attribute__ ((visibility ("default")))
void	show_alloc_mem(void)
{
//	memory_metadata();
	size_t	size = 0;
	size += print_zone(g_zone);
	write(1, "Total : ", 8);
	ft_print_dec(size);
	write(1, " bytes\n", 7);
}

