#include "ft_malloc.h"

int	is_zone_clear(struct mem_block *zone)
{
	enum	zone_type	type = get_zone_type(zone);

	if (IS_ZONE_LARGE(zone) && IS_BLOCK_FREE(zone))
		return (1);
	else if (IS_ZONE_LARGE(zone))
		return (0);
	struct mem_block	*block_node = zone;
	while (	(type == ZONE_TYPE_TINY && (void *)block_node < ZONE_LIMIT_TINY(zone)) || \
		(type == ZONE_TYPE_SMALL && (void *)block_node < ZONE_LIMIT_SMALL(zone)))
	{
		if (!IS_BLOCK_FREE(block_node))
			return (0);
		block_node = (void  *)ALIGN_DOWN16(block_node->next_block);
	}
	return (1);
}
