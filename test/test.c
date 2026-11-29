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
	if (!malloc(17))
		write(1, "err\n", 4);
	if (!malloc(1))
		write(1, "err\n", 4);
	if (!malloc(24))
		write(1, "err\n", 4);
	if (!malloc(100))
		write(1, "err\n", 4);
	if (!malloc(200))
		write(1, "err\n", 4);
	int i = 0;
	while (i < 500)
	{
		if (!malloc(30))
			write(1, "err\n", 4);
		i++;
	}
	show_alloc_mem();
}

int	main(void)
{
	test_case_0();
	test_case_1();
}

