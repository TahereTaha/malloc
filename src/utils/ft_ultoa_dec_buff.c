#include "utils.h"
#include <stdlib.h>

static int	num_dec_len(unsigned long n)
{
	if (n == 0)
		return (1);
	int i = 0;
	while (n)
	{
		n /= 10;
		i++;
	}
	return (i);
}

char	*ft_ultoa_dec_buff(unsigned long n, enum buffering_strat strat, char *usr_buff)
{
	static char	static_buff[MY_ULONG_MAX_DEC_LEN + 1];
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

	buff[num_len] = '\0';
	int i = num_len - 1;
	while (i >= 0)
	{
		buff[i] = '0' + (n % 10);
		n /= 10;
		i--;
	}
	return (buff);
}

