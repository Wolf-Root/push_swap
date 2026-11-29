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

#include "../includes/push_swap.h"
#include <stdio.h>
#include <unistd.h>

int	parse_args(int argc, char **argv, t_strategy *strategy)
{
	if (argv[1][0] == '-' || argv[2][1] == '-')
	{
		printf("True\n");
		if (ft_strcmp(argv[0], "--bench"))
			strategy->bench = 1;
		else if (ft_strcmp(argv[0], "--simple"))
			strategy->simple = 1;
		else if (ft_strcmp(argv[0], "--medium"))
			strategy->medium = 1;
		else if (ft_strcmp(argv[0], "--complex"))
			strategy->complex = 1;
		else if (ft_strcmp(argv[0], "--adaptive"))
			strategy->adaptive = 1;
		else
		{
			write(1, "Error\n", 6);
			return 0;
		};
	}

	printf("bench = %d\n", strategy->bench);
	printf("simple = %d\n", strategy->simple);
	printf("medium = %d\n", strategy->medium);
	printf("complex = %d\n", strategy->complex);
	printf("adaptive = %d\n", strategy->adaptive);

	return 0;
}

int main(int argc, char **argv)
{
	t_strategy	*strategy;

	if (argc < 2)
		return (0);
	
	strategy = (t_strategy *) malloc(sizeof(t_strategy));
	if (!strategy)
		return 0;
	parse_args(argc, argv, strategy);

	return (0);	
}