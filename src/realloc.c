#include "ft_malloc.h"

#include <stddef.h>
#include <stdlib.h>

#include "libft_ext.h"

#include "utils.h"

__attribute__ ((visibility ("default")))
void	*realloc(void *ptr, size_t size)
{
#ifdef BONUS_THREADED
	enter_mutex_alloc();
#endif
#ifdef BONUS_DEBUG_LOG
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
	if (debug_level && (debug_level[0] == '1' || debug_level[0] == '2'))
	{
		write(1, "realloc: ", 9);
		write(1, "request of: ", 12);
		ft_print_dec(size);
		write(1, "\n", 1);
	}
#endif
	void	*new_alloc = malloc(size);
	struct mem_block	*block = get_block(ptr);

	size_t	old_size = get_block_size(block);

	if (old_size < size)
		ft_memcpy(new_alloc, ptr, old_size);
	else
		ft_memcpy(new_alloc, ptr, size);
	free(ptr);
#ifdef BONUS_THREADED
	exit_mutex_alloc();
#endif
	return (new_alloc);
}
