/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabutair <mabutair@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:47:09 by mabutair          #+#    #+#             */
/*   Updated: 2026/12/23 11:47:36 by mabutair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putunknown(char spec)
{
	if (ft_putchar('%') == -1)
		return (-1);
	if (ft_putchar(spec) == -1)
		return (-1);
	return (2);
}

static int	ft_check_format(char spec, va_list args)
{
	if (spec == 'c')
		return (ft_putchar(va_arg(args, int)));
	if (spec == 's')
		return (ft_putstr(va_arg(args, char *)));
	if (spec == 'p')
		return (ft_putptr(va_arg(args, void *)));
	if (spec == 'd' || spec == 'i')
		return (ft_putnbr(va_arg(args, int)));
	if (spec == 'u')
		return (ft_putunsigned(va_arg(args, unsigned int)));
	if (spec == 'x')
		return (ft_puthex(va_arg(args, unsigned int), "0123456789abcdef"));
	if (spec == 'X')
		return (ft_puthex(va_arg(args, unsigned int), "0123456789ABCDEF"));
	if (spec == '%')
		return (ft_putchar('%'));
	return (ft_putunknown(spec));
}

static int	ft_parse_format(const char *format, va_list args)
{
	int	i;
	int	count;
	int	tmp;

	i = -1;
	count = 0;
	while (format[++i] != '\0')
	{
		if (format[i] == '%')
		{
			if (format[++i] == '\0')
				return (-1);
			tmp = ft_check_format(format[i], args);
		}
		else
			tmp = ft_putchar(format[i]);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;

	if (!format)
		return (-1);
	va_start(args, format);
	count = ft_parse_format(format, args);
	va_end(args);
	return (count);
}
