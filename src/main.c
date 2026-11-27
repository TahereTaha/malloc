#include <stddef.h>
#include <unistd.h>

void	free(void *ptr)
{
	(void)ptr;
}

void	*malloc(size_t size)
{
	write(1, "hola\n", 5);
	(void)size;
	return (NULL);
}

void	*realloc(void *ptr, size_t size)
{
	(void)ptr;
	(void)size;
	return (NULL);
}

