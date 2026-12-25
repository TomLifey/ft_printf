/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabutair <mabutair@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 11:25:41 by mabutair          #+#    #+#             */
/*   Updated: 2026/12/23 11:55:32 by mabutair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned int n, char *base)
{
	int	count;
	int	tmp;

	count = 0;
	if (n >= 16)
	{
		tmp = ft_puthex(n / 16, base);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	if (ft_putchar(base[n % 16]) == -1)
		return (-1);
	count += 1;
	return (count);
}
