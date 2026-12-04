#ifndef FT_MALLOC_H
# define FT_MALLOC_H

# include <stddef.h>

# define DEBUG 0




//	everithing will be aligned to 16 bytes.
//	the granularity of every allocation will be down to 16 bytes.
//	all allocation will have a block info in the previos 16 bytes of their start.

# define ALIGN_DOWN16(x)	((unsigned long)(x) & ~15)
# define ALIGN_UP16(x)		(ALIGN_DOWN16((x) + 15))

# define PAGE_SIZE		(sysconf(_SC_PAGESIZE))
# define MIN_LARGE_SIZE 	(4098)
# define MAX_SMALL_SIZE		(MIN_LARGE_SIZE - 16)
# define MIN_SMALL_SIZE		(256)
# define MAX_TINY_SIZE		(MIN_SMALL_SIZE - 16)
# define MIN_TINY_SIZE		(16)

// 	both pointers will allways point to 16 bytes alligned locations leaving free
// the bottom 4 bits that will serve as bit fields to store diferent indicators.
// 	the memory block holds information on the allocation witch includes some 
// status info and the next and previous block, other information like the size of 
// the allocation are extrapolated from the position of the next block. 
// 	if it is a zone header then the next will point to the next zone header and 
// the prev will hold the location of the next block.
// 	the bit field on next contains:
// 		- bottom 1st bit represents if the block is the zone header.
// 		- bottom 2nd bit represents if the zone header is tiny.
// 		- bottom 3rd bit represents if the zone header is small.
// 		- bottom 4th bit represents if the zone header is large.
// 	the bits field on prev contains:
// 		- bottom 1st bit represents if the memory block is free.
struct mem_block
{
	void	*next;
	void	*prev;
}
__attribute__ ((aligned (16)));

//	defines for the bit field on next
# define BLOCK_BIT_HEADER_ZONE	(1 << 0)
# define ZONE_BIT_TYPE_TINY	(1 << 1)
# define ZONE_BIT_TYPE_SMALL	(1 << 2)
# define ZONE_BIT_TYPE_LARGE	(1 << 3)

//	defines for the bit field on prev
# define BLOCK_BIT_FREE		(1 << 0)

# define IS_BLOCK_ZONE_HEADER(x)	((unsigned long)((x)->next) & BLOCK_BIT_HEADER_ZONE)
# define IS_ZONE_TINY(x)		((unsigned long)((x)->next) & ZONE_BIT_TYPE_TINY)
# define IS_ZONE_SMALL(x)		((unsigned long)((x)->next) & ZONE_BIT_TYPE_SMALL)
# define IS_ZONE_LARGE(x)		((unsigned long)((x)->next) & ZONE_BIT_TYPE_LARGE)

# define IS_BLOCK_FREE(x)		((unsigned long)((x)->prev) & BLOCK_BIT_HEADER_ZONE)

extern struct mem_block	*g_zone;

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
