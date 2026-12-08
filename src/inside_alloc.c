#include "ft_malloc.h"

#include <pthread.h>

#ifdef BONUS
void	enter_mutex_alloc(void)
{
	if (!g_mutex.inited)
	{
		pthread_mutex_init(&g_mutex.mutex, NULL);
		g_mutex.inited = 1;
	}
	if (!g_mutex.nesting_level)
	{
		write(1, "lock\n", 5);
		pthread_mutex_lock(&g_mutex.mutex);
	}
	g_mutex.nesting_level++;
}

void	exit_mutex_alloc(void)
{
	g_mutex.nesting_level--;
	if (!g_mutex.nesting_level)
		pthread_mutex_unlock(&g_mutex.mutex);
}
#endif
