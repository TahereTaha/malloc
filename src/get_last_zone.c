#include "ft_malloc.h"

#include <stddef.h>

struct mem_block	*get_last_zone(void)
{
	struct mem_block	*zone_node = g_zone;
	struct mem_block	*last_zone = NULL;
	while (zone_node)
	{
		last_zone = zone_node;
		zone_node = (void *)ALIGN_DOWN16(zone_node->extra);
	}
	return (last_zone);
}
