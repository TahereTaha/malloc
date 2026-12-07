#include "ft_malloc.h"

#include <stdlib.h>

struct mem_block	*get_prev_zone(struct mem_block *zone)
{
	if (zone == g_zone)
		return (NULL);
	struct mem_block	*zone_node = g_zone;
	while (zone_node)
	{
		if ((struct mem_block *)ALIGN_DOWN16(zone_node->extra) == zone)
			return (zone_node);
		zone_node = (void *)ALIGN_DOWN16(zone_node->extra);
	}
	return (NULL);
}
