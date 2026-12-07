#include "ft_malloc.h"

#include "utils.h"

int	get_zone_count(enum zone_type type)
{
	int i = 0;
	struct mem_block	*zone_node = g_zone;
	while (zone_node)
	{
		if (get_zone_type(zone_node) == type)
			i++;
		zone_node = (void *) ALIGN_DOWN16((unsigned long)zone_node->extra);
	}
	return (i);
}
