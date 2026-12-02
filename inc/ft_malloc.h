#ifndef FT_MALLOC_H
# define FT_MALLOC_H

# include <stddef.h>

# define DEBUG 0

//	usfulll defines.
# define PAGE_SIZE sysconf(_SC_PAGESIZE)
# define ALIGN_16(x) ((((x) + 15) & ~15))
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

enum	zone_type
{
	TINY,
	SMALL,
	LARGE
};

struct	mem_zone 
{
	struct mem_zone		*next;
	struct mem_zone		*prev;
	enum zone_type		type;
	struct mem_block	*first_block;
}
__attribute__ ((aligned (16)));


extern struct mem_zone	*g_zone;

//	private or helper functions.

struct mem_zone	*alloc_zone(void);

//struct mem_zone		*get_mem_zone(void *ptr);
//struct mem_block	*get_mem_block(void *ptr);

void	print_malloc(void *ptr);
void	print_free(void *ptr);
size_t	align_to_page(size_t size);

//	public functions.

void	show_alloc_mem(void);

void	free(void *ptr);
void	*malloc(size_t size);
void	*realloc(void *ptr, size_t size);

# include <unistd.h>

#endif
