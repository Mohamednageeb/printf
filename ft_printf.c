#include "ft_printf.h"

/*
** STEP 4 - plain text only.
** TODO:
**  1. declare a va_list and an int counter
**  2. va_start(...)
**  3. walk format char by char: write() each char, counter++
**  4. va_end(...)
**  5. return the counter
** Delete the (void) line and the return 0 when you start.
*/
int	ft_printf(const char *format, ...)
{
	int		i ;
	int		count;
	va_list	ap;
	va_start(ap , format);
	i = 0 ;
	count = 0;

	while(format[i] != '\0')
	{
		if(format[i] == '%')
		{
			if(format[i + 1] == 'c')
				count += ft_print_char(&ap);
			else if (format [i +1] == 's')
				count += ft_print_str(&ap);
			else if(format[i+1] == '%')
			{
				write(1 ,"%", 1 );
				count++;
			}
			i +=2;
		}
		else
		{
			write (1 ,&format[i], 1);
	 		count ++ ;
			 i++ ;
		}

	 
	}

	va_end(ap);
	return(count);
}
