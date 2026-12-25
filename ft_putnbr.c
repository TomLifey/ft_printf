/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabutair <mabutair@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 20:46:16 by mabutair          #+#    #+#             */
/*   Updated: 2026/12/23 11:54:23 by mabutair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr(int n)
{
	long	num;
	int		count;
	int		tmp;

	count = 0;
	num = n;
	if (num < 0)
	{
		if (ft_putchar('-') == -1)
			return (-1);
		count++;
		num = -num;
	}
	if (num >= 10)
	{
		tmp = ft_putnbr(num / 10);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	if (ft_putchar((num % 10) + '0') == -1)
		return (-1);
	count += 1;
	return (count);
}
