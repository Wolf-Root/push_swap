/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:56:56 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/17 20:23:15 by yaboualk         ###   ########.fr       */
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

static int	add_number(char *arg, t_stack *a)
{
	int	value;

	if (!parse_int(arg, &value))
		return (0);
	if (is_in_stack(a, value))
		return (0);
	return (stack_add_back(a, value));
}

static int	add_parts(char **parts, t_stack *a)
{
	int	i;

	if (!parts || !parts[0])
		return (0);
	i = 0;
	while (parts[i])
	{
		if (!add_number(parts[i], a))
			return (0);
		i++;
	}
	return (1);
}

static int	handle_arg(char *arg, t_strategy *strategy, t_stack *a)
{
	char	**parts;
	int		ok;

	if (strategy)
	{
		if (arg[0] == '-' && arg[1] == '-')
			return (parse_flag(arg, strategy));
	}
	parts = ft_split(arg, ' ');
	ok = add_parts(parts, a);
	free_parts(parts);
	return (ok);
}

int	parse_args(int argc, char **argv, t_strategy *strategy, t_stack *a)
{
	int		i;
	t_node	*tmp;

	i = 1;
	while (i < argc)
	{
		if (!handle_arg(argv[i], strategy, a))
		{
			while (a->top)
			{
				tmp = a->top->next;
				free(a->top);
				a->top = tmp;
			}
			a->size = 0;
			return (0);
		}
		i++;
	}
	return (1);
}
