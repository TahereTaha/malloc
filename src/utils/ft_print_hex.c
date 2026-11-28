#include "utils.h"

#include "libft_ext.h"

void	ft_print_hex(unsigned long n)
{
	char	*num_str = ft_ultoa_hex_buff(n, STATIC, NULL);
	write(1, num_str, ft_strlen(num_str));
}
