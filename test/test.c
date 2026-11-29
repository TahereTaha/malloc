#include "ft_malloc.h"

#include "libft_ext.h"

//	test that the function show_alloc_mem works
static void	test_case_0(void)
{
	char	*test_name = "\ntest 0\n\n";
	write(1, test_name, ft_strlen(test_name));
	show_alloc_mem();
}

//	allocate some memory and dealocate it.
static void	test_case_1(void)
{
	char	*test_name = "\ntest 1\n\n";
	write(1, test_name, ft_strlen(test_name));
	void	*ptr_11 = malloc(4000);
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
	free(ptr_8);
	free(ptr_9);
	free(ptr_10);
	free(ptr_11);
	show_alloc_mem();
}

//	try to write and read information in diferent pointers.
static void	test_case_2(void)
{
	char	*test_name = "\ntest 2\n\n";
	write(1, test_name, ft_strlen(test_name));
	char	*str1 = malloc(33);
	show_alloc_mem();
	str1[32] = '\0';
	str1[31] = '\0';
	str1[30] = '\0';
	str1[29] = '\0';
	str1[0] = '\0';
	if (!str1[0])
		ft_printf("hola\n");
	ft_printf("the ptr is %p\n", str1);
	ft_printf("mem contents small before write >>%s<<\n", str1);
//	ft_memset(str1, 'A', 32);
	ft_printf("mem_contents small after write >>%s<<\n", str1);
}


int	main(void)
{
	test_case_0();
	test_case_1();
	test_case_2();
}

