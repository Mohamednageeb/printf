#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	ft_convert(char c, va_list *ap);
int	ft_print_char(va_list *ap);
int	ft_print_str(va_list *ap);
int	ft_print_base(unsigned long n, char *digits, unsigned long base);
int	ft_print_ptr(va_list *ap);
int	ft_print_nbr(va_list *ap);
int	ft_print_unsigned(va_list *ap);
int	ft_print_hex(va_list *ap, char *digits);

#endif