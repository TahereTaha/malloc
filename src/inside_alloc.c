#include "ft_malloc.h"


#ifdef BONUS_THREADED

#include <pthread.h>
#include <stdlib.h>

#include "utils.h"

static __thread int	nesting_level = 0;

void	enter_mutex_alloc(void)
{
#ifdef BONUS_DEBUG_LOG
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
	if (debug_level && debug_level[0] == '2')
	{
		write(1, "alloc_mutex: ", 13);
		write(1, "entering alloc: ", 16);
		write(1, "nesting level: ", 15);
		ft_print_dec(nesting_level);
		write(1, "\n", 1);
	}
#endif
	if (!g_mutex.inited)
	{
#ifdef BONUS_DEBUG_LOG
		if (debug_level && debug_level[0] == '2')
		{
			write(1, "alloc_mutex: ", 13);
			write(1, "initializing mutex\n", 19);
		}
#endif
		pthread_mutex_init(&g_mutex.mutex, NULL);
		g_mutex.inited = 1;
	}
	if (!nesting_level)
	{
#ifdef BONUS_DEBUG_LOG
		if (debug_level && debug_level[0] == '2')
		{
			write(1, "alloc_mutex: ", 13);
			write(1, "mutex lock triger\n", 18);
		}
#endif
		pthread_mutex_lock(&g_mutex.mutex);
	}
	nesting_level++;
}

void	exit_mutex_alloc(void)
{
	nesting_level--;
#ifdef BONUS_DEBUG_LOG
	char	*debug_level = getenv("MALLOC_DEBUG_LOG");
	if (debug_level && debug_level[0] == '2')
	{
		write(1, "alloc_mutex: ", 13);
		write(1, "exiting alloc: ", 16);
		write(1, "nesting level: ", 15);
		ft_print_dec(nesting_level);
		write(1, "\n", 1);
	}
#endif
	if (!nesting_level)
	{
#ifdef BONUS_DEBUG_LOG
		if (debug_level && debug_level[0] == '2')
		{
			write(1, "alloc_mutex: ", 13);
			write(1, "mutex unlock triger\n", 20);
		}
#endif
		pthread_mutex_unlock(&g_mutex.mutex);
	}
}
#endif
