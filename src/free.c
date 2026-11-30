#include "ft_malloc.h"

#include <sys/mman.h>
#include <stddef.h>

static struct mem_block	*get_mem_block(void *ptr)
{
	return (&((struct mem_block *)ptr)[-1]);
}

static struct mem_zone	*get_mem_zone(void *ptr)
{
	struct mem_block	*node = get_mem_block(ptr);
	while (node->prev)
	{
		node = node->prev;
	}
	return (&((struct mem_zone *)node)[-1]);
}

static int	is_zone_empty(struct mem_zone *zone)
{
	struct mem_block	*node = zone->first_block;
	while (node)
	{
		if (!node->free)
			return (0);
		node = node->next;
	}
	return (1);
}

static size_t	align_to_page(size_t size)
{
	size_t	page_count = 0;
	page_count += size / PAGE_SIZE;
	if (size % PAGE_SIZE)
		page_count++;
	return (page_count * PAGE_SIZE);
}

#include "utils.h"

void	print_free(void *ptr)
{
	write(1, "free:\t", 6);
	ft_print_hex((unsigned long)ptr);
	write(1, "\n", 1);
}

void	free(void *ptr)
{
//	print_free(ptr);
	if (!ptr)
		return ;
	struct mem_block	*block = get_mem_block(ptr);
	struct mem_zone		*zone = get_mem_zone(ptr);


	block->free = 1;
	if (is_zone_empty(zone))
	{
		if (!zone->prev && !zone->next)
			g_zone = zone->next;
		else if (!zone->prev)
		{
			g_zone = zone->next;
			zone->next->prev = NULL;
		}
		else if (zone->next && zone->prev)
		{
			zone->prev->next = zone->next;
			zone->next->prev = zone->prev;
		}
		else if (!zone->next)
			zone->prev->next = NULL;
		
		if (zone->type == LARGE)
			munmap(zone, \
				align_to_page(sizeof(struct mem_zone) \
						+ sizeof(struct mem_block) \
						+ block->size));
		else
			munmap(zone, PAGE_SIZE * 1);
	}
}

