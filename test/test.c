#include "ft_malloc.h"

#include "libft_ext.h"

//	test that the function show_alloc_mem works
void	test_case_0(void)
{
	char	*test_name = "\ntest 0\n\n";
	write(1, test_name, ft_strlen(test_name));
	show_alloc_mem();
}

//	allocate and dealocate some tiny allocations.
void	test_case_1(void)
{
	char	*test_name = "\ntest 1\n\n";
	write(1, test_name, ft_strlen(test_name));
	
	void	*ptr_1 = malloc(17);
	void	*ptr_2 = malloc(1);
	void	*ptr_3 = malloc(24);
	void	*ptr_4 = malloc(100);
	void	*ptr_5 = malloc(29);
	void	*ptr_6 = malloc(33);
	show_alloc_mem();
	free(ptr_1);
	free(ptr_2);
	free(ptr_3);
	free(ptr_4);
	free(ptr_5);
	free(ptr_6);
	show_alloc_mem();
}

//	allocate and dealocate many similar tiny allocations.
void	test_case_2(void)
{
	char	*test_name = "\ntest 2\n\n";
	write(1, test_name, ft_strlen(test_name));
	void	*alloc_arr[500];
	show_alloc_mem();
	int i = 0;
	while(i < 500)
	{
		alloc_arr[i] = malloc(240);
		i++;
	}
	show_alloc_mem();
	i = 50;
	while (i < 300)
	{
		free(alloc_arr[i]);
		alloc_arr[i] = NULL;
		i++;
	}
	show_alloc_mem();
	i = 0;
	while (i < 500)
	{
		free(alloc_arr[i]);
		i++;
	}
	show_alloc_mem();
}

//	allocate and dealocate many dissimilar tiny allocations.
void	test_case_3(void)
{
	char	*test_name = "\ntest 3\n\n";
	write(1, test_name, ft_strlen(test_name));

	void	*alloc_arr[1200];
	show_alloc_mem();
	int i = 0;
	while (i < 1200)
	{
		alloc_arr[i] = malloc(i % 200);
		i++;
	}
	show_alloc_mem();
	i = 300;
	while (i < 900)
	{
		free(alloc_arr[i]);
		alloc_arr[i] = NULL;
		i++;
	}
	show_alloc_mem();
	i = 0;
	while (i < 1200)
	{
		free(alloc_arr[i]);
		i++;
	}
}

//	allocate and dealocate some small allocations.
void	test_case_4(void)
{
	char	*test_name = "\ntest 4\n\n";
	write(1, test_name, ft_strlen(test_name));
	void	*alloc_arr[4];
	show_alloc_mem();
	alloc_arr[0] = malloc(256);
	alloc_arr[1] = malloc(300);
	alloc_arr[2] = malloc(1265);
	alloc_arr[3] = malloc(4080);
	show_alloc_mem();
	free(alloc_arr[0]);
	free(alloc_arr[1]);
	free(alloc_arr[2]);
	free(alloc_arr[3]);
	show_alloc_mem();
}

//	allocate and dealocate many similar small allocations.
void	test_case_5(void)
{
	char	*test_name = "\ntest 5\n\n";
	write(1, test_name, ft_strlen(test_name));
	void	*alloc_arr[500];
	show_alloc_mem();
	int i = 0;
	while(i < 500)
	{
		alloc_arr[i] = malloc(4080);
		i++;
	}
	show_alloc_mem();
	i = 50;
	while (i < 300)
	{
		free(alloc_arr[i]);
		alloc_arr[i] = NULL;
		i++;
	}
	show_alloc_mem();
	i = 0;
	while (i < 500)
	{
		free(alloc_arr[i]);
		i++;
	}
	show_alloc_mem();
}

//	allocate and dealocate many dissimilar small allocations.
void	test_case_6(void)
{
	char	*test_name = "\ntest 6\n\n";
	write(1, test_name, ft_strlen(test_name));
	void	*alloc_arr[500];
	show_alloc_mem();
	int i = 0;
	while(i < 500)
	{
		alloc_arr[i] = malloc((((unsigned long)i * 96004813) % (4080 - 256)) + 256);
		i++;
	}
	show_alloc_mem();
	i = 50;
	while (i < 300)
	{
		free(alloc_arr[i]);
		alloc_arr[i] = NULL;
		i++;
	}
	show_alloc_mem();
	i = 0;
	while (i < 500)
	{
		free(alloc_arr[i]);
		i++;
	}
	show_alloc_mem();
}

//	allocate and dealocate some large allocations.
void	test_case_7(void)
{
	char	*test_name = "\ntest 7\n\n";
	write(1, test_name, ft_strlen(test_name));
	show_alloc_mem();
	void	*ptr1 = malloc(23198);
	void	*ptr2 = malloc(4096 * 4096);
	void	*ptr3 = malloc(4096);
	show_alloc_mem();
	free(ptr1);
	free(ptr2);
	free(ptr3);
	show_alloc_mem();
}

//	testng de defragmentation.
void	test_case_8(void)
{
	char	*test_name = "\ntest 8\n\n";
	write(1, test_name, ft_strlen(test_name));
	write(1, "\nP1\n\n", 5);
	show_alloc_mem();
	void	*alloc_arr[32];
	int	i = 0;
	while (i < 32)
	{
		alloc_arr[i] = malloc(256);
		i++;
	}
	write(1, "\nP2\n\n", 5);
	show_alloc_mem();
	i = 1;
	while (i < 32)
	{
		free(alloc_arr[i]);
		i++;
	}
	void	*ptr1 = malloc(256);
	void	*ptr2 = malloc(256);
	void	*ptr = malloc(2000);
	write(1, "\nP3\n\n", 5);
	show_alloc_mem();
	free(ptr1);
	free(ptr2);
	free(ptr);
	free(alloc_arr[0]);
	write(1, "\nP4\n\n", 5);
	show_alloc_mem();
}

#ifdef BONUS_HEX_DUMP
//	testing the hex dump of the memory.
void	test_case_9(void)
{
	char	*test_name = "\ntest 8\n\n";
	write(1, test_name, ft_strlen(test_name));
	
	char	*ptr1 = malloc(13);
	ft_memset(ptr1, '\0', 13);

	char	*ptr2 = malloc(15);
	ft_memset(ptr2, 'a', 15);
	
	char	*ptr3 = malloc(300);
	ft_memset(ptr3, 0xff, 300);

	ptr3[3] = '\0';
	ptr3[7] = '\0';
	ptr3[100] = '\0';

	char	*ptr4 = malloc(500);
	ft_memset(ptr4, 'A', 500);

	show_alloc_mem();	
	write(1, "\nP1\n\n", 5);
	show_alloc_mem_hex_dump();
	write(1, "\nP2\n\n", 5);
	show_alloc_mem_hex_dump_ptr(ptr1);
	show_alloc_mem_hex_dump_ptr(ptr3);
	write(1, "\nP3\n\n", 5);
	show_alloc_mem();	
	write(1, "\nP4\n\n", 5);
	free(ptr1);
	free(ptr2);
	free(ptr3);
	free(ptr4);
	show_alloc_mem();	
}
#endif

#ifdef BONUS_HISTORY
//	testing the history of the alloc .
void	test_case_10(void)
{
	char	*test_name = "\ntest 8\n\n";
	write(1, test_name, ft_strlen(test_name));

	write(1, "\nP1\n\n", 5);
	alloc_clear_history();
	write(1, "\nP2\n\n", 5);
	show_alloc_mem_history();
	char	*ptr1 = malloc(10);
	char	*ptr2 = malloc(10);
	write(1, "\nP3\n\n", 5);
	show_alloc_mem_history();
	char	*ptr3 = malloc(10);
	char	*ptr4 = malloc(10);
	char	*ptr5 = malloc(10);
	write(1, "\nP4\n\n", 5);
	show_alloc_mem_history();
	free(ptr1);
	free(ptr3);
	free(ptr5);
	write(1, "\nP5\n\n", 5);
	show_alloc_mem_history();
	ptr1 = malloc(10);
	write(1, "\nP6\n\n", 5);
	show_alloc_mem_history();
	free(ptr1);
	free(ptr2);
	free(ptr4);
	write(1, "\nP7\n\n", 5);
	show_alloc_mem_history();
	alloc_clear_history();
}
#endif

int	main(void)
{
	test_case_0();
	test_case_1();
	test_case_2();
	test_case_3();
	test_case_4();
	test_case_5();
	test_case_6();
	test_case_7();
	test_case_8();	// defragmentation test.
#ifdef BONUS_HEX_DUMP
	test_case_9();
#endif
#ifdef BONUS_HISTORY
	test_case_10();
#endif
}

