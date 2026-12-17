 #include "ft_printf.h"
// int	ft_printf(const char *format, ...)
// {
// 	int		i ;
// 	int		count;
// 	va_list	ap;
// 	va_start(ap , format);
// 	i = 0 ;
// 	count = 0;

// 	while(format[i] != '\0')
// 	{
// 		if(format[i] == '%')
// 		{
// 			if(format[i + 1] == 'c')
// 				count += ft_print_char(&ap);
// 			else if (format [i +1] == 's')
// 				count += ft_print_str(&ap);
// 			else if (format [i +1] == 'p')	
// 				count +=ft_print_ptr(&ap);
// 			else if (format [i +1] == 'd' || format[i + 1]== 'i')
// 				count +=ft_print_nbr(&ap);
// 			else if (format [i +1] == 'u')
// 				count +=ft_print_unsigned(&ap);
// 			else if(format [i +1] == 'x')
// 				count+=ft_print_hex(&ap ,"0123456789abcdef");
// 			else if(format[i +1] == 'X')
// 				count+=ft_print_hex(&ap , "0123456789ABCDEF");
// 			else if(format[i+1] == '%')
// 			{
// 				write(1 ,"%", 1 );
// 				count++;
// 			}
// 			i +=2;
// 		}
// 		else
// 		{
// 			write (1 ,&format[i], 1);
// 	 		count ++ ;
// 			 i++ ;
// 		}

	 
// 	}

// 	va_end(ap);
// 	return(count);

	
// }

#include "ft_printf.h"

int	ft_convert(char c, va_list *ap)
{
	int	count;

	count = 0;
	if (c == 'c')
		count += ft_print_char(ap);
	else if (c == 's')
		count += ft_print_str(ap);
	else if (c == 'p')
		count += ft_print_ptr(ap);
	else if (c == 'd' || c == 'i')
		count += ft_print_nbr(ap);
	else if (c == 'u')
		count += ft_print_unsigned(ap);
	else if (c == 'x')
		count += ft_print_hex(ap, "0123456789abcdef");
	else if (c == 'X')
		count += ft_print_hex(ap, "0123456789ABCDEF");
	else if (c == '%')
		count += write(1, "%", 1);
	return (count);
}

int	ft_printf(const char *format, ...)
{
	int		i;
	int		count;
	va_list	ap;

	va_start(ap, format);
	i = 0;
	count = 0;
	while (format[i] != '\0')
	{
		if (format[i] == '%' && format[i + 1] != '\0')
		{
			count += ft_convert(format[i + 1], &ap);
			i += 2;
		}
		else if (format[i] == '%')
			i++;
		else
		{
			write(1, &format[i], 1);
			count++;
			i++;
		}
	}
	va_end(ap);
	return (count);
}