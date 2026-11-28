#include "ft_malloc.h"

#include <stddef.h>
#include <unistd.h>

#include "libft_ext.h"

struct zones	g_zones = {NULL, NULL, NULL};

struct zones	set_up_zones(void)
{
	struct zones zones;
	zones.tiny = alloc_zone();
	zones.small = alloc_zone();
	zones.small = alloc_zone();
	
	return (zones);
}

