/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:56:56 by yaboualk          #+#    #+#             */
/*   Updated: 2026/11/28 21:17:41 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"
#include <stdio.h>
#include <unistd.h>

static int parse_flag(const char *arg, t_strategy *strategy)
{
	if (!ft_strcmp(arg, "--bench"))
		strategy->bench = 1;
	else if (!ft_strcmp(arg, "--simple"))
		strategy->strategy = "--simple";
	else if (!ft_strcmp(arg, "--medium"))
		strategy->strategy = "--medium";
	else if (!ft_strcmp(arg, "--complex"))
		strategy->strategy = "--complex";
	else if (!ft_strcmp(arg, "--adaptive"))
		strategy->strategy = "--adaptive";
	else
		return (0);
	return (1);
}

static int handle_arg(char *arg, t_strategy *strategy, t_stack *a)
{
	int value;

	if (arg[0] == '-' && arg[1] == '-')
		return (parse_flag(arg, strategy));
	if (!parse_int(arg, &value))
		return (0);
	if (stack_has(a, value))
		return (0);
	return (stack_add_back(a, value));
}

int parse_args(int argc, char **argv, t_strategy *strategy, t_stack *a)
{
	int i;

	i = 1;
	while (i < argc)
	{
		if (!handle_arg(argv[i], strategy, a))
		{
			stack_free(a);
			return (0);
		}
		i++;
	}
	return (1);
}
