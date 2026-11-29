/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 20:56:54 by yaboualk          #+#    #+#             */
/*   Updated: 2026/11/28 21:13:43 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

int main(int argc, char **argv)
{
	t_strategy	*strategy;

	if (argc == 1)
		return (0);
	
	strategy = (t_strategy *) malloc(sizeof(t_strategy));
	if (!strategy)
		return 0;
	// parse_args(argc, **argv, *strategy);
	parse_args(argc, argv, strategy);

	return (0);	
}