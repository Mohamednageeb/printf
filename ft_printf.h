#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *  , ...);
int ft_print_char(va_list *ap);
int ft_print_str(va_list *ap);

#endif
