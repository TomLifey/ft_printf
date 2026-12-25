/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabutair <mabutair@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 20:44:50 by mabutair          #+#    #+#             */
/*   Updated: 2026/12/23 11:48:21 by mabutair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr(char *str)
{
	int	index;

	index = 0;
	if (!str)
		return (write(1, "(null)", 6));
	while (str[index] != '\0')
	{
		if (write(1, &str[index], 1) == -1)
			return (-1);
		index++;
	}
	return (index);
}
