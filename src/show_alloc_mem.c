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
			write(1, "free : ", 7);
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
			write(1, "\tTINY", 5);
		else if (type == SMALL)
			write(1, "\tSMALL", 6);
		else
			write(1, "\tLARGE", 6);
		write(1, " : ", 3);
		ft_print_hex((unsigned long)zone);
		write(1, "\n", 1);
		size += print_blocks(zone->first_block);
		zone = zone->next;
	}
	return (size);
}

void	show_alloc_mem(void)
{
	size_t	size = 0;
	size += print_zone(g_zone);
	write(1, "Total : ", 8);
	ft_print_dec(size);
	write(1, " bytes\n", 7);
}

