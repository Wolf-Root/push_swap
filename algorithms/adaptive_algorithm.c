/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_algorithm.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:39:48 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/12 20:25:17 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

void	adaptive_algorithm(t_stack *a, t_stack *b,
	t_ops_count *ops_count, double disorder)
{
	if (disorder < 0.2)
		simple(a, b, ops_count);
	else if (disorder >= 0.2 && disorder < 0.5)
		medium_chunk_based(a, b, ops_count);
	else
		complex_algorithm(a, b, ops_count);
}
