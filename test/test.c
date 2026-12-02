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
	void	*ptr_12 = malloc(4016);
	void	*ptr_13 = malloc(4032);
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
	free(ptr_12);
	free(ptr_13);
	show_alloc_mem();
}

//	try to write and read information in diferent pointers.
static void	test_case_2(void)
{
	char	*test_name = "\ntest 2\n\n";
	write(1, test_name, ft_strlen(test_name));
	char	*str1 = malloc(33);
	char	*str2 = malloc(1);
	char	*str3 = malloc(100);
	show_alloc_mem();
	//	str1
	str1[32] = '\0';
	ft_printf("the ptr is %p\n", str1);
	ft_printf("mem contents small before write >>%s<<\n", str1);
	ft_memset(str1, 'A', 32);
	ft_printf("mem_contents small after write >>%s<<\n", str1);
	//	str2
	ft_printf("the ptr is %p\n", str2);
	ft_printf("mem contents before write >>%c<<\n", *str2);
	str2[0] = 'A';
	ft_printf("mem contents after write >>%c<<\n", *str2);
	//	str3
	str3[99] = '\0';
	ft_printf("the ptr is %p\n", str3);
	ft_printf("mem contents before write >>%s<<\n", str3);
	ft_memset(str3, 'B', 99);
	ft_printf("mem contents after write >>%s<<\n", str3);

	free(str1);
	free(str2);
	free(str3);
	show_alloc_mem();
}

//	try to write close to the end of the 
static	void	test_case_3(void)
{
	return;
	char	*test_name = "\ntest 3\n\n";
	write(1, test_name, ft_strlen(test_name));
	
	char	*str0 = malloc(960);
	char	*str1 = malloc(960);
	char	*str2 = malloc(960);
	char	*str3 = malloc(960);
	show_alloc_mem();
	free(str0);
	free(str1);
	free(str2);
	free(str3);
}

#include <unistd.h>

int	main(void)
{
	test_case_0();
	test_case_1();
	test_case_2();
	test_case_3();
}

