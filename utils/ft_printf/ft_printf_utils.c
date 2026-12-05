/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:53:57 by yaboualk          #+#    #+#             */
/*   Updated: 2026/11/17 10:47:38 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr(char *str)
{
	if (!str)
		return (write (1, "(null)", 6));
	return (write(1, str, ft_strlen(str)));
}

int	ft_puthexa(unsigned long n, char format)
{
	int			count;
	int			res;
	const char	*base;

	if (format == 'X')
		base = "0123456789ABCDEF";
	else
		base = "0123456789abcdef";
	count = 0;
	if (n >= 16)
	{
		count = ft_puthexa(n / 16, format);
		if (count == -1)
			return (-1);
	}
	res = ft_putchar((base[n % 16]));
	if (res == -1)
		return (-1);
	return (count + res);
}

static int	ft_putdigits(unsigned long nbr)
{
	int	count;
	int	res;

	count = 0;
	if (nbr >= 10)
	{
		count = ft_putdigits(nbr / 10);
		if (count == -1)
			return (-1);
	}
	res = ft_putchar((nbr % 10) + '0');
	if (res == -1)
		return (-1);
	return (count + res);
}

int	ft_putnbr(long nbr)
{
	int		count;

	if (nbr >= 0)
		return (ft_putdigits(nbr));
	if (ft_putchar('-') == -1)
		return (-1);
	count = ft_putdigits(-nbr);
	if (count == -1)
		return (-1);
	return (count + 1);
}

int	ft_putptr(void *ptr)
{
	int	count;
	int	res;

	if (!ptr)
		return (write(1, "(nil)", 5));
	count = write(1, "0x", 2);
	if (count == -1)
		return (-1);
	res = ft_puthexa((unsigned long) ptr, 'x');
	if (res == -1)
		return (-1);
	return (count + res);
}
