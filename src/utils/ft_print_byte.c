#include "utils.h"

#include "libft_ext.h"

# define HEX_NUMS "0123456789ABCDEF"

static char	*ft_uctoa_hex(unsigned char n)
{
	static char	static_buff[MY_ULONG_MAX_HEX_LEN + 1];
	char		*buff;
	int		num_len = 2;
	buff = static_buff;
	
	buff[num_len] = '\0';
	buff[0] = '0';
	buff[1] = '0';
	int i = num_len - 1;
	while (i >= 0)
	{
		buff[i] = HEX_NUMS[n % 16];
		n /= 16;
		i--;
	}
	return (buff);
}


void	ft_print_byte(unsigned char n)
{
	char	*num_str = ft_uctoa_hex(n);
	write(1, num_str, ft_strlen(num_str));
}
