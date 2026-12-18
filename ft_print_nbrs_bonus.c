/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_nbrs_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mnageeb <mnageeb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:40:00 by mnageeb           #+#    #+#             */
/*   Updated: 2026/12/18 21:40:00 by mnageeb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ft_print_base(unsigned long n, char *digits, unsigned long base)
{
	int	count;

	count = 0;
	if (n >= base)
		count += ft_print_base(n / base, digits, base);
	write(1, &digits[n % base], 1);
	return (count + 1);
}

int	ft_print_ptr(va_list *ap)
{
	void	*ptr;

	ptr = va_arg(*ap, void *);
	if (ptr == NULL)
	{
		write(1, "(nil)", 5);
		return (5);
	}
	write(1, "0x", 2);
	return (2 + ft_print_base((unsigned long)ptr, "0123456789abcdef", 16));
}

int	ft_print_nbr(va_list *ap)
{
	long	n;
	int		count;

	n = va_arg(*ap, int);
	count = 0;
	if (n < 0)
	{
		write(1, "-", 1);
		count++;
		n = -n;
	}
	return (count + ft_print_base(n, "0123456789", 10));
}

int	ft_print_unsigned(va_list *ap)
{
	unsigned int	n;

	n = va_arg(*ap, unsigned int);
	return (ft_print_base(n, "0123456789", 10));
}

int	ft_print_hex(va_list *ap, char *digits)
{
	unsigned int	n;

	n = va_arg(*ap, unsigned int);
	return (ft_print_base(n, digits, 16));
}
