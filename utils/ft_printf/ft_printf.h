/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:20:44 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/05 21:35:30 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdarg.h>

// ft_printf.c
size_t	ft_strlen(char *str);
int		ft_putchar(int c);
int		ft_printf(const char *format, ...);

// ft_printf_utils.c 
int		ft_putstr(char *str);
int		ft_puthexa(unsigned long n, char format);
int		ft_putnbr(long nbr);
int		ft_putptr(void *ptr);
int		ft_putpercent(int n);

#endif
