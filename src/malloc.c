#include "ft_malloc.h"

#include <stddef.h>
#include <sys/mman.h>

static struct mem_block	*first_fit_mem_block(size_t size)
{
	enum zone_type	type;
	if (size > MAX_TINY_SIZE)
		type = SMALL;
	else
		type = TINY;
	struct mem_zone	*zone_node = g_zone;
	if (!zone_node)
	{
		g_zone = alloc_zone();
		if (!g_zone)
			return (NULL);
		g_zone->type = type;
		return (g_zone->first_block);
	}
	struct mem_zone	*zone_last;
	while (zone_node)
	{
		struct mem_block	*block_node = zone_node->first_block;
		while (zone_node->type == type && block_node)
		{
			if (block_node->free && block_node->size >= size)
				return (block_node);
			block_node = block_node->next;
		}
		zone_last = zone_node;
		zone_node = zone_node->next;
	}
	zone_last->next = alloc_zone();
	if (!zone_last->next)
		return (NULL);
	zone_last->next->type = type;
	zone_last->next->prev = zone_last;
	return (zone_last->next->first_block);
}

static void	*alloc_tiny(size_t size)
{
	//	find the first fit block.
	struct mem_block	*first = first_fit_mem_block(size);
	if (!first)
	{
		return (NULL);
	}

	//	try to split it.
	size_t	min_block_size = MIN_TINY_SIZE + sizeof(struct mem_block);
	if (first->size >= size + min_block_size)
	{
		struct mem_block	*second_half = (void *)first \
						       + size \
						       + sizeof(struct mem_block);
		second_half->prev = first;
		second_half->next = NULL;
		second_half->free = 1;
		second_half->data = second_half + 1;
		second_half->size = first->size - size - sizeof(struct mem_block);
		first->size = size;
		first->next = second_half;
	}
	first->free = 0;
//	print_malloc(first->data);
	return (first->data);
}

static void	*alloc_small(size_t size)
{
	//	find the first fit block.
	struct mem_block	*first = first_fit_mem_block(size);
	if (!first)
	{
		return (NULL);
	}

	//	try to split it.
	size_t	min_block_size = MIN_SMALL_SIZE + sizeof(struct mem_block);
	if (first->size >= size + min_block_size)
	{
		struct mem_block	*second_half = (void *)first \
						       + size \
						       + sizeof(struct mem_block);
		second_half->prev = first;
		second_half->next = NULL;
		second_half->free = 1;
		second_half->data = second_half + 1;
		second_half->size = first->size - size - sizeof(struct mem_block);
		first->size = size;
		first->next = second_half;
	}
	first->free = 0;
//	print_malloc(first->data);
	return (first->data);
}

static size_t	align_to_page(size_t size)
{
	size_t	page_count = 0;
	page_count += size / PAGE_SIZE;
	if (size % PAGE_SIZE)
		page_count++;
	return (page_count * PAGE_SIZE);
}

static void	*alloc_large(size_t size)
{
	size_t map_size = align_to_page(sizeof(struct mem_zone) + sizeof(struct mem_block) + size);

	void	*mem;
	mem = mmap(NULL, \
			map_size, \
			PROT_READ | PROT_WRITE, \
			MAP_PRIVATE | MAP_ANONYMOUS, \
			-1, 0);
	
	if (mem == MAP_FAILED)
		return (NULL);
	
	struct mem_zone	*zone = mem;
	zone->prev = NULL;
	zone->next = NULL;
	zone->type = LARGE;
	zone->first_block = (struct mem_block *)(zone + 1);
	if (!g_zone)
		g_zone = zone;
	else
	{
		struct mem_zone	*node = g_zone;
		struct mem_zone	*last = NULL;
		while (node)
		{
			last = node;
			node = node->next;
		}
		last->next = zone;
		zone->prev = last;
	}
	
	struct mem_block	*block = zone->first_block;
	block->prev = NULL;
	block->next = NULL;
	block->size = size;
	block->data = block + 1;
	block->free = 0;
//	print_malloc(block->data);
	return (block->data);
}

#include "utils.h"

void	print_malloc(void *ptr)
{
	write(1, "malloc:\t", 8);
	ft_print_hex((unsigned long)ptr);
	write(1, "\n", 1);
}

void	*malloc(size_t size)
{
//	write(1, "\nP\n\n", 4);
	if (size == 0)
		return (NULL);
	size = ALIGN_16(size);
	if (size < MAX_TINY_SIZE)
		return (alloc_tiny(size));
	else if (size < MAX_SMALL_SIZE)
		return (alloc_small(size));
	return (alloc_large(size));
}

