#include "ft_malloc.h"

struct mem_block	*g_zone = NULL;
#ifdef BONUS_THREADED
struct alloc_mutex	g_mutex = {0};
#endif
#ifdef BONUS_HISTORY
struct alloc_history	*g_history;
#endif
