/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:19:30 by yaboualk          #+#    #+#             */
/*   Updated: 2026/11/17 10:46:33 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

size_t	ft_strlen(char *str)
{
	size_t	len;

	len = 0;
	while (*str++)
		len++;
	return (len);
}

int	ft_putchar(int c)
{
	unsigned char	ch;

	ch = (unsigned char) c;
	return (write(1, &ch, 1));
}

static int	ft_handle_format(char format, va_list *list)
{
	if (format == 'c')
		return (ft_putchar(va_arg(*list, int)));
	if (format == 's')
		return (ft_putstr(va_arg(*list, char *)));
	if (format == 'd' || format == 'i')
		return (ft_putnbr(va_arg(*list, int)));
	if (format == 'u')
		return (ft_putnbr(va_arg(*list, unsigned int)));
	if (format == 'x' || format == 'X')
		return (ft_puthexa(va_arg(*list, unsigned int), format));
	if (format == 'p')
		return (ft_putptr(va_arg(*list, void *)));
	if (format == '%')
		return (ft_putchar('%'));
	if (ft_putchar('%') == -1)
		return (-1);
	if (ft_putchar(format) == -1)
		return (-1);
	return (2);
}

static int	ft_format(const char *format, va_list *list)
{
	int	count;
	int	res;

	count = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (!*format)
				break ;
			res = ft_handle_format(*format, list);
		}
		else
			res = ft_putchar(*format);
		if (res == -1)
			return (-1);
		count += res;
		format++;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	list;
	int		count;

	if (!format)
		return (-1);
	va_start(list, format);
	count = ft_format(format, &list);
	va_end(list);
	return (count);
}
