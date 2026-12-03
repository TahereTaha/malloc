#ifndef FT_MALLOC_H
# define FT_MALLOC_H

# include <stddef.h>

# define DEBUG 0

//	usfulll defines.
# define PAGE_SIZE		sysconf(_SC_PAGESIZE)
# define MIN_TINY_SIZE		16
# define MAX_TINY_SIZE		128
# define MIN_SMALL_SIZE		144
# define MAX_SMALL_SIZE 	1024

struct mem_block
{
	unsigned int	prev_ofset;
	unsigned int	size;
};

# define ZONE_BIT_TYPE_TINY	(1 << 0)
# define ZONE_BIT_TYPE_SMALL	(1 << 1)
# define ZONE_BIT_TYPE_LARGE	(1 << 2)

struct mem_zone 
{
	void	*next;		// this value is page aligned. 
				// the botom 3 bits encode what type of zone it is
	struct mem_block;
};

# define IS_ZONE_TINY	(x) ((x)->next & ZONE_BIT_TYPE_TINY)
# define IS_ZONE_SMALL	(x) ((x)->next & ZONE_BIT_TYPE_SMALL)
# define IS_ZONE_LARGE	(x) ((x)->next & ZONE_BIT_TYPE_LARGE)

extern struct mem_zone	*g_zone;

//	private or helper functions.

size_t	align_up(size_t number, size_t aligment);
size_t	align_down(size_t number, size_t aligment);

//	public functions.

void	show_alloc_mem(void);

void	free(void *ptr);
void	*malloc(size_t size);
void	*realloc(void *ptr, size_t size);

# include <unistd.h>

#endif
