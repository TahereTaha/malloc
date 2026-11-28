#ifndef FT_MALLOC_H
# define FT_MALLOC_H

# include <stddef.h>


//	usfulll defines.
# define PAGE_SIZE sysconf(_SC_PAGESIZE)
# define ALIGN_16(x) (((x) + 15 & ~15))
# define MIN_TINY_SIZE		ALIGN_16(1)
# define MAX_TINY_SIZE		128
# define MIN_SMALL_SIZE		ALIGN_16(129)
# define MAX_SMALL_SIZE 	1024

struct	mem_block
{
	struct	mem_block	*next;
	struct	mem_block	*prev;
	void			*data;
	size_t			size;
	int			free;
}
__attribute__ ((aligned (16)));

struct	mem_zone 
{
	struct mem_zone		*next;
	struct mem_block	*first_block;
}
__attribute__ ((aligned (16)));

struct	zones
{
	struct mem_zone	*tiny;
	struct mem_zone	*small;
	struct mem_zone	*large;
};

enum	zone_type
{
	TINY,
	SMALL,
	LARGE
};

extern struct zones	g_zones;

//	private or helper functions.

struct mem_zone	*alloc_zone(void);

struct zones	set_up_zones(void);

//	public functions.

void	show_alloc_mem(void);

void	free(void *ptr);
void	*malloc(size_t size);
void	*realloc(void *ptr, size_t size);

# include <unistd.h>

#endif
