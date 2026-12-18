/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mnageeb <mnageeb@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:40:00 by mnageeb           #+#    #+#             */
/*   Updated: 2026/12/18 21:40:00 by mnageeb          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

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
