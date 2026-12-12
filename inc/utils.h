#ifndef UTILS_H
# define UTILS_H

# include <stddef.h>
# include <unistd.h>

# define MY_ULONG_MAX_HEX_LEN 20
# define MY_ULONG_MAX_DEC_LEN 18

enum	buffering_strat
{
	STATIC,
	USER_PROVIDED,
	MALLOCED
};

char	*ft_ultoa_dec_buff(unsigned long n, enum buffering_strat strat, char *buff);
char	*ft_ultoa_hex_buff(unsigned long n, enum buffering_strat strat, char *buff);

void	ft_print_byte(unsigned char n);
void	ft_print_hex(unsigned long n);
void	ft_print_dec(unsigned long n);

#endif
