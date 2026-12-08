#include "ft_malloc.h"

#include <pthread.h>

#ifdef BONUS

static __thread int	nesting_level = 0;

void	enter_mutex_alloc(void)
{
	if (!g_mutex.inited)
	{
		pthread_mutex_init(&g_mutex.mutex, NULL);
		g_mutex.inited = 1;
	}
	if (!nesting_level)
		pthread_mutex_lock(&g_mutex.mutex);
	nesting_level++;
}

void	exit_mutex_alloc(void)
{
	nesting_level--;
	if (!nesting_level)
		pthread_mutex_unlock(&g_mutex.mutex);
}
#endif
