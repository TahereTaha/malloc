#include "ft_malloc.h"

enum zone_type	zone_type_range(size_t size)
{
	if (size == 0)
		return (ZONE_TYPE_ERR);
	if (size <= MAX_TINY_SIZE)
		return (ZONE_TYPE_TINY);
	if (size <= MAX_SMALL_SIZE)
		return (ZONE_TYPE_SMALL);
	return (ZONE_TYPE_LARGE);
}
