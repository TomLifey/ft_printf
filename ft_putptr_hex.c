/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr_hex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabutair <mabutair@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 11:06:12 by mabutair          #+#    #+#             */
/*   Updated: 2026/12/23 11:57:57 by mabutair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putptr_hex(unsigned long n)
{
	int	count;
	int	tmp;

	count = 0;
	if (n >= 16)
	{
		tmp = ft_putptr_hex(n / 16);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	if (ft_putchar("0123456789abcdef"[n % 16]) == -1)
		return (-1);
	count += 1;
	return (count);
}

int	ft_putptr(void *ptr)
{
	int	count;
	int	tmp;
	int	re_value;

	if (!ptr)
		return (write(1, "(nil)", 5));
	count = write(1, "0x", 2);
	if (count == -1)
		return (-1);
	tmp = ft_putptr_hex((unsigned long)ptr);
	if (tmp == -1)
		return (-1);
	re_value = count + tmp;
	return (re_value);
}
