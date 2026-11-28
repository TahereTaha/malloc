#include "utils.h"
#include <stdlib.h>

static int	num_dec_len(unsigned long n)
{
	if (n == 0)
		return (1);
	int i = 0;
	while (n)
	{
		n /= 16;
		i++;
	}
	return (i);
}

# define HEX_NUMS "0123456789ABCDEF"

char	*ft_ultoa_hex_buff(unsigned long n, enum buffering_strat strat, char *usr_buff)
{
	static char	static_buff[MY_ULONG_MAX_HEX_LEN + 1];
	char		*buff;
	int		num_len = num_dec_len(n);
	if (strat == STATIC)
		buff = static_buff;
	else if (strat == USER_PROVIDED)
		buff = usr_buff;
	else
		buff = malloc(sizeof(char) * (num_len + 1));
	
	if (!buff)
		return (NULL);

	buff[num_len + 2] = '\0';
	int i = num_len + 2 - 1;
	while (i >= 0)
	{
		buff[i] = HEX_NUMS[n % 16];
		n /= 16;
		i--;
	}
	buff[0] = '0';
	buff[1] = 'x';
	return (buff);
}

