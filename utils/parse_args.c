/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:56:56 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/01 11:12:22 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	parse_flag(const char *arg, t_strategy *strategy)
{
	if (!ft_strcmp(arg, "--bench") && strategy->bench != 1)
		return (strategy->bench = 1, 1);
	if (!ft_strcmp(arg, "--simple") && strategy->is_there_strategy == 0)
	{
		strategy->strategy = "--simple";
		return (strategy->is_there_strategy = 1, 1);
	}
	if (!ft_strcmp(arg, "--medium") && strategy->is_there_strategy == 0)
	{
		strategy->strategy = "--medium";
		return (strategy->is_there_strategy = 1, 1);
	}
	if (!ft_strcmp(arg, "--complex") && strategy->is_there_strategy == 0)
	{
		strategy->strategy = "--complex";
		return (strategy->is_there_strategy = 1, 1);
	}
	if (!ft_strcmp(arg, "--adaptive") && strategy->is_there_strategy == 0)
	{
		strategy->strategy = "--adaptive";
		return (strategy->is_there_strategy = 1, 1);
	}
	return (0);
}

static int	handle_arg(char *arg, t_strategy *strategy, t_stack *a)
{
	int	value;

	if (arg[0] == '-' && arg[1] == '-')
		return (parse_flag(arg, strategy));
	if (!parse_int(arg, &value))
		return (0);
	if (is_in_stack(a, value))
		return (0);
	return (stack_add_back(a, value));
}

int	parse_args(int argc, char **argv, t_strategy *strategy, t_stack *a)
{
	int	i;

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
