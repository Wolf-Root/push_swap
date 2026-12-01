/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_int.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:02:38 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/01 11:51:39 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	in_range(long n, int sign)
{
	if (sign == -1)
	{
		if (-n < INT_MIN)
			return (0);
	}
	else if (n > INT_MAX)
		return (0);
	return (1);
}

static int	get_sign(const char *s, int *i)
{
	int	sign;

	sign = 1;
	if (s[*i] == '-')
		sign = -1;
	if (s[*i] == '-' || s[*i] == '+')
		(*i)++;
	return (sign);
}

int	parse_int(const char *s, int *value)
{
	long	n;
	int		sign;
	int		i;

	i = 0;
	sign = get_sign(s, &i);
	if (!s[i])
		return (0);
	n = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		n = (n * 10) + (s[i++] - '0');
		if (!in_range(n, sign))
			return (0);
	}
	*value = (int)(n * sign);
	return (1);
}
