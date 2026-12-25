/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putunsigned.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabutair <mabutair@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 11:24:14 by mabutair          #+#    #+#             */
/*   Updated: 2026/12/23 11:56:43 by mabutair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putunsigned(unsigned int n)
{
	int	count;
	int	tmp;

	count = 0;
	if (n >= 10)
	{
		tmp = ft_putunsigned(n / 10);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	if (ft_putchar((n % 10) + '0') == -1)
		return (-1);
	count += 1;
	return (count);
}
