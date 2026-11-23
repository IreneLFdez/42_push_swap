/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 18:16:04 by ilopez-f          #+#    #+#             */
/*   Updated: 2026/11/14 15:35:48 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr_count(char *str, int out)
{
	int	i;

	i = 0;
	if (!str)
		return (ft_putstr_count("(null)", out));
	while (str[i])
	{
		ft_putchar(str[i], out);
		i++;
	}
	return (i);
}

int	ft_print_ptr_count(void *ptr, int out)
{
	int	count;

	count = 0;
	if (!ptr)
		count = ft_putstr_count("(nil)", out);
	else
	{
		count = ft_putstr_count("0x", out);
		count += ft_putnbr_base_count((unsigned long long)ptr,
				"0123456789abcdef", out);
	}
	return (count);
}

int	ft_parse_format(char format, va_list *args, int out)
{
	int	count;

	count = 0;
	if (format == 'c')
		count = ft_putchar(va_arg(*args, int), out);
	else if (format == 's')
		count = ft_putstr_count(va_arg(*args, char *), out);
	else if (format == 'd' || format == 'i')
		count = ft_putnbr_count(va_arg(*args, int), out);
	else if (format == 'u')
		count = ft_putnbr_base_count(va_arg(*args, unsigned int),
				"0123456789", out);
	else if (format == 'x')
		count = ft_putnbr_base_count(va_arg(*args, unsigned int),
				"0123456789abcdef", out);
	else if (format == 'X')
		count = ft_putnbr_base_count(va_arg(*args, unsigned int),
				"0123456789ABCDEF", out);
	else if (format == 'p')
		count += ft_print_ptr_count(va_arg(*args, void *), out);
	else if (format == 'f')
		count += ft_putfloat_count(va_arg(*args, double), out);
	else if (format == '%')
		count = ft_putchar('%', out);
	return (count);
}

int	ft_printf(char const *format, ...)
{
	int		i;
	int		count;
	va_list	args;

	i = 0;
	count = 0;
	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%' && format[i + 1])
		{
			count += ft_parse_format(format[i + 1], &args, 1);
			i += 2;
		}
		else
		{
			ft_putchar(format[i], 1);
			i++;
			count++;
		}
	}
	va_end(args);
	return (count);
}

int	ft_printf_err(char const *format, ...)
{
	int		i;
	int		count;
	va_list	args;

	i = 0;
	count = 0;
	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%' && format[i + 1])
		{
			count += ft_parse_format(format[i + 1], &args, 2);
			i += 2;
		}
		else
		{
			ft_putchar(format[i], 2);
			i++;
			count++;
		}
	}
	va_end(args);
	return (count);
}
