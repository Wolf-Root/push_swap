/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:53:57 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/16 14:09:48 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/ft_printf.h"

int	ft_putstr(char *str)
{
	if (!str)
		return (write (2, "(null)", 6));
	return (write(2, str, ft_strlen(str)));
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

static int	ft_putdecimal(long decimal)
{
	int	count;
	int	res;

	count = 0;
	if (decimal == 100)
		decimal = 0;
	if (ft_putchar('.') == -1)
		return (-1);
	if (decimal < 10)
	{
		res = ft_putchar('0');
		if (res == -1)
			return (-1);
		count += res;
	}
	res = ft_putnbr(decimal);
	if (res == -1)
		return (-1);
	return (count + res + 1);
}

int	ft_putfloat(double nbr)
{
	long	integer;
	long	decimal;
	int		count;
	int		res;

	count = 0;
	if (nbr < 0)
	{
		if (ft_putchar('-') == -1)
			return (-1);
		count++;
		nbr = -nbr;
	}
	integer = (long)nbr;
	decimal = (long)((nbr - integer) * 100 + 0.5);
	if (decimal == 100)
		integer++;
	res = ft_putnbr(integer);
	if (res == -1)
		return (-1);
	count += res;
	res = ft_putdecimal(decimal);
	if (res == -1)
		return (-1);
	return (count + res);
}
