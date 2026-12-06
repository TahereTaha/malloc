#include "ft_malloc.h"

#include <stddef.h>
#include <sys/mman.h>

static void	*alloc_tiny(size_t size)
{
	(void)get_first_fit(size);
	(void)size;
	return (NULL);
}

__attribute__ ((visibility ("default")))
void	*malloc(size_t size)
{
	size = ALIGN_UP16(size);

	void	*allocation;

	enum zone_type	type = zone_type_range(size);

	switch (type) 
	{
	case ZONE_TYPE_TINY: 
		allocation = alloc_tiny(size);
	case ZONE_TYPE_SMALL:
		write(1, "not implemented\n", 16);
		allocation = NULL;
	case ZONE_TYPE_LARGE:
		write(1, "not implemented\n", 16);
		allocation = NULL;
	default :
		allocation = NULL;
	}
	return (allocation);
}

