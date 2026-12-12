#include "ft_malloc.h"

#include <sys/mman.h>
#include <stddef.h>
#include <stdlib.h>

#include "utils.h"

#ifdef BONUS_HISTORY

static struct alloc_history	*get_last_history(void)
{
	struct alloc_history	*node = g_history;
	struct alloc_history	*prev = NULL;
	while (node)
	{
		prev = node;
		node = node->next;
	}
	return (prev);
}

void	mem_history_add(enum allocator_action action, void *ptr)
{
	struct alloc_history	*hist;
	hist	= mmap(NULL, \
			PAGE_SIZE, \
			PROT_READ | PROT_WRITE, \
			MAP_PRIVATE | MAP_ANONYMOUS, \
			-1, 0);
	if (hist == MAP_FAILED)
		return ;
	hist->next = NULL;
	hist->action = action;
	hist->ptr = ptr;
	
	struct alloc_history	*last = get_last_history();
	if (!last)
		g_history = hist;
	else
		last->next = hist;
}

__attribute__ ((visibility ("default")))
void	show_alloc_mem_history(void)
{
# ifdef BONUS_THREADED
	enter_mutex_alloc();
# endif
	if (!g_history)
	{
		write(1, "no history\n", 11);
		return ;
	}
	size_t	i = 0;
	struct alloc_history	*node = g_history;
	while (node)
	{
		ft_print_dec(i);
		write(1, ": ", 2);
		if (node->action == ACTION_ALLOC)
			write(1, "alloc:   ", 9);
		else
			write(1, "dealloc: ", 9);
		ft_print_hex((unsigned long)node->ptr);
		write(1, "\n", 1);
		i++;
		node = node->next;
	}
# ifdef BONUS_THREADED
	exit_mutex_alloc();
# endif
}

__attribute__ ((visibility ("default")))
void	alloc_clear_history(void)
{
# ifdef BONUS_THREADED
	enter_mutex_alloc();
# endif
	if (!g_history)
		return ;
	struct alloc_history	*node = g_history;
	struct alloc_history	*next = node->next;
	while (node)
	{
		next = node->next;
		munmap(node, PAGE_SIZE);
		node = next;
	}
	g_history = NULL;
# ifdef BONUS_THREADED
	exit_mutex_alloc();
# endif
}

#endif

