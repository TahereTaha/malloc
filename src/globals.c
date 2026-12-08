#include "ft_malloc.h"

struct mem_block	*g_zone = NULL;
#ifdef BONUS
struct alloc_mutex	g_mutex = {0};
#endif

