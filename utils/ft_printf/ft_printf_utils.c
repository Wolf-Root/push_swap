/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:53:57 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/05 21:32:26 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr(char *str)
{
	if (!str)
		return (write (1, "(null)", 6));
	return (write(1, str, ft_strlen(str)));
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

int	ft_putpercent(int n)
{
	int	count;
	int	res;

	count = 0;
	res = ft_putnbr(n / 100);
	if (res == -1)
		return (-1);
	count += res;
	res = ft_putchar('.');
	if (res == -1)
		return (-1);
	count += res;
	if (n % 100 < 10)
	{
		res = ft_putchar('0');
		if (res == -1)
			return (-1);
		count += res;
	}
	res = ft_putnbr(n % 100);
	if (res == -1)
		return (-1);
	count += res;
	return (count);
}
