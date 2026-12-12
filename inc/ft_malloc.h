#ifndef FT_MALLOC_H
# define FT_MALLOC_H

# include <stddef.h>

//	everithing will be aligned to 16 bytes.
//	the granularity of every allocation will be down to 16 bytes.
//	all allocation will have a block info in the previos 16 bytes of their start.

# define ALIGN_DOWN16(x)	((unsigned long)(x) & ~15)
# define ALIGN_UP16(x)		(ALIGN_DOWN16((x) + 15))

# define PAGE_SIZE		(sysconf(_SC_PAGESIZE))
# define MIN_LARGE_SIZE 	(4096)
# define MAX_SMALL_SIZE		(MIN_LARGE_SIZE - 16)
# define MIN_SMALL_SIZE		(256)
# define MAX_TINY_SIZE		(MIN_SMALL_SIZE - 16)
# define MIN_TINY_SIZE		(16)

# ifdef BONUS

#  define BONUS_THREADED
#  define BONUS_DEBUG_LOG
#  define BONUS_DEFRAGMENT
#  define BONUS_HISTORY
#  define BONUS_HEX_DUMP

# endif

//
// 	both pointers will allways point to 16 bytes alligned locations leaving free
// the bottom 4 bits that will serve as bit fields to store diferent indicators.
//
// 	the memory block holds information on the allocation witch includes some 
// status info and the next block and the previous block on extra, other information 
// like the size of the allocation are extrapolated from the position of the next
// block.
//
// 	if it is a zone header then the extra will point to the next zone header.
//
// 	the bit field on the lower 4 bits of the first pointer:
// 		- bottom 1st bit represents if the block is the zone header.
// 		- bottom 2nd bit represents if the zone header is tiny.
// 		- bottom 3rd bit represents if the zone header is small.
// 		- bottom 4th bit represents if the zone header is large.
// 	the bit field on the lower 4 bits of the second pointer:
// 		- bottom 1st bit represents if the memory block is free.


struct mem_block
{
	struct mem_block	*next_block;
	struct mem_block	*extra;
}
__attribute__ ((aligned (16)));

//	defines for the bit field on the first pointer.
# define BLOCK_BIT_HEADER_ZONE	(1 << 0)
# define ZONE_BIT_TYPE_TINY	(1 << 1)
# define ZONE_BIT_TYPE_SMALL	(1 << 2)
# define ZONE_BIT_TYPE_LARGE	(1 << 3)

//	defines for the bit field on the second pointer.
# define BLOCK_BIT_FREE		(1 << 0)

# define GET_1ST_BIT_FIELD(x)	 ((unsigned long)( ((void **)(x))[0] ) & 15)
# define GET_2ND_BIT_FIELD(x)	 ((unsigned long)( ((void **)(x))[1] ) & 15)

# define IS_BLOCK_ZONE_HEADER(x) ((unsigned long)( ((void **)(x))[0] ) & BLOCK_BIT_HEADER_ZONE)
# define IS_ZONE_TINY(x)	 ((unsigned long)( ((void **)(x))[0] ) & ZONE_BIT_TYPE_TINY)
# define IS_ZONE_SMALL(x)	 ((unsigned long)( ((void **)(x))[0] ) & ZONE_BIT_TYPE_SMALL)
# define IS_ZONE_LARGE(x)	 ((unsigned long)( ((void **)(x))[0] ) & ZONE_BIT_TYPE_LARGE)

# define IS_BLOCK_FREE(x)	 ((unsigned long)( ((void **)(x))[1] ) & BLOCK_BIT_HEADER_ZONE)

# define PAGE_LENGTH_ZONE_TINY	(7)
//# define PAGE_LENGTH_ZONE_SMALL	(2) // for testing defragmentations.
# define PAGE_LENGTH_ZONE_SMALL	(100)

# define ZONE_BUFFER	(1)

# define ZONE_LIMIT_TINY(x)	((void *)(x) + PAGE_LENGTH_ZONE_TINY * PAGE_SIZE)
# define ZONE_LIMIT_SMALL(x)	((void *)(x) + PAGE_LENGTH_ZONE_SMALL * PAGE_SIZE)

# define MIN_ALLOC_SIZE_TINY	(sizeof(struct mem_block) + MIN_TINY_SIZE)
# define MIN_ALLOC_SIZE_SMALL	(sizeof(struct mem_block) + MIN_SMALL_SIZE)
# define MIN_ALLOC_SIZE_LARGE	(sizeof(struct mem_block) + MIN_LARGE_SIZE)

# define GET_BLOCK_NEXT(x)	((void *) ALIGN_DOWN16((unsigned long)((x)->next_block)))
# define GET_BLOCK_PREV(x)	((void *) ALIGN_DOWN16((unsigned long)((x)->extra)))

extern struct mem_block		*g_zone;

enum zone_type
{
	ZONE_TYPE_ERR,
	ZONE_TYPE_TINY,
	ZONE_TYPE_SMALL,
	ZONE_TYPE_LARGE
};

//	private or helper functions.

enum zone_type		zone_type_range(size_t size);

enum zone_type		get_zone_type(struct mem_block *zone);
size_t			get_block_size(struct mem_block *zone);

struct mem_block	*get_first_fit(size_t size);

struct mem_block	*alloc_tiny_zone(void);
struct mem_block	*alloc_small_zone(void);
struct mem_block	*alloc_large_zone(size_t size);


struct mem_block	*get_block(void *ptr);
struct mem_block	*get_zone(void *ptr);
struct mem_block	*block_get_zone(struct mem_block *ptr);

int			is_zone_clear(struct mem_block *zone);

struct mem_block	*get_prev_zone(struct mem_block *zone);
struct mem_block	*get_last_zone(void);

int			get_zone_count(enum zone_type type);

struct mem_block	*get_next_block(struct mem_block *block, enum zone_type type);
struct mem_block	*get_prev_block(struct mem_block *block);

//	this function serves to indicate when to lock the mutex.

# ifdef BONUS_THREADED
#  include <pthread.h>
struct alloc_mutex
{
	int		inited;
	pthread_mutex_t	mutex;
};

extern struct alloc_mutex	g_mutex;

void	enter_mutex_alloc(void);
void	exit_mutex_alloc(void);
# endif
# ifdef BONUS_HEX_DUMP

void	show_alloc_mem_hex_dump_ptr(void *ptr);
void	show_alloc_mem_hex_dump(void);

# endif
# ifdef BONUS_HISTORY

enum allocator_action
{
	ACTION_ALLOC,
	ACTION_DEALLOC
};

struct alloc_history
{
	struct alloc_history	*next;
	enum allocator_action	action;
	void			*ptr;
};

extern struct alloc_history	*g_history;

void	mem_history_add(enum allocator_action action, void *ptr);

void	show_alloc_mem_history(void);
void	alloc_clear_history(void);

# endif

//	public functions.

void	show_alloc_mem(void);

void	free(void *ptr);
void	*malloc(size_t size);
void	*realloc(void *ptr, size_t size);

#include <unistd.h>

#endif
