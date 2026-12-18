/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mnageeb <mnageeb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:40:00 by mnageeb           #+#    #+#             */
/*   Updated: 2026/12/18 21:40:00 by mnageeb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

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
