#include "ft_malloc.h"

enum zone_type	get_zone_type(struct mem_block *zone)
{
	if (!IS_BLOCK_ZONE_HEADER(zone))
		return (ZONE_TYPE_ERR);
	if (IS_ZONE_TINY(zone))
		return (ZONE_TYPE_TINY);
	if (IS_ZONE_SMALL(zone))
		return (ZONE_TYPE_SMALL);
	if (IS_ZONE_LARGE(zone))
		return (ZONE_TYPE_LARGE);
	return (ZONE_TYPE_ERR);
}
