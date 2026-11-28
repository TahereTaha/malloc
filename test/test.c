#include "ft_malloc.h"

static void	test_case_0(void)
{
	show_alloc_mem();
}

static void	test_case_1(void)
{
	g_zones.tiny = alloc_zone();
	show_alloc_mem();
}

int	main(void)
{
	test_case_0();
	test_case_1();
}

