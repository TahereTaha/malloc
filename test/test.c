#include "ft_malloc.h"

#include "libft_ext.h"

static void	test_case_0(void)
{
	char	*test_name = "\ntest 0\n\n";
	write(1, test_name, ft_strlen(test_name));
	show_alloc_mem();
}

static void	test_case_1(void)
{
	char	*test_name = "\ntest 1\n\n";
	write(1, test_name, ft_strlen(test_name));
	void	*ptr_1 = malloc(17);
	void	*ptr_2 = malloc(1);
	void	*ptr_3 = malloc(1000);
	void	*ptr_4 = malloc(24);
	void	*ptr_5 = malloc(100);
	void	*ptr_6 = malloc(200);
	void	*ptr_7 = malloc(1000);
	void	*ptr_8 = malloc(1000);
	void	*ptr_9 = malloc(1000);
	void	*ptr_10 = malloc(1000);
	show_alloc_mem();
	free(ptr_1);
	free(ptr_2);
	free(ptr_3);
	free(ptr_4);
	free(ptr_5);
	free(ptr_6);
	free(ptr_7);
	show_alloc_mem();
	free(ptr_8);
	free(ptr_9);
	free(ptr_10);
	show_alloc_mem();
}

int	main(void)
{
	test_case_0();
	test_case_1();
}

