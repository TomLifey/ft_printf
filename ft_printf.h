/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabutair <mabutair@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 14:44:33 by mabutair          #+#    #+#             */
/*   Updated: 2026/12/23 11:26:28 by mabutair         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H

# define FT_PRINTF_H

# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	ft_putchar(char chr);
int	ft_putstr(char *str);
int	ft_putnbr(int n);
int	ft_putptr(void *ptr);
int	ft_putunsigned(unsigned int n);
int	ft_puthex(unsigned int n, char *base);

#endif
