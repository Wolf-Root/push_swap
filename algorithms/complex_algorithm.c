/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_algorithm.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:39:51 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/10 16:23:58 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int get_max_bits(t_stack *a)
{
	int i;
	int max_rank;

	max_rank = a->size - 1;
	i = 0;
	while (max_rank > 0)
	{
		max_rank /= 2;
		i++;
	}
	return (i);	
}

static int get_bit_index(int rank_number, int max_index)
{
	int i;
	int result_modulo;

	i = 0;
	if (rank_number == 0)
		return (rank_number % 2);
	while (i <= max_index)
	{
		result_modulo = rank_number % 2;
		rank_number /= 2;
		i++;
	}
	return (result_modulo);
}

static void process_passes(t_stack *a, t_stack *b, t_ops_count *ops_count, int max_index)
{
	int size_a;

	size_a = a->size;
	while (size_a > 0)
	{
		if (get_bit_index(a->top->rank, max_index) == 1)
			ra(a, ops_count);
		else 
			pb(a, b, ops_count);
		size_a--;
	}
	while (b->size > 0)
		pa(a, b, ops_count);
}

void	complex_algorithm(t_stack *a, t_stack *b, t_ops_count *ops_count)
{
	int max_bits;
	int bits;

	if (a->size < 2)
		return ;
	else if (a->size == 2)
		sa(a, ops_count);
	else if (a->size == 3)
		sort_three(a, ops_count);
	else
	{ 
		bits = 0;
		max_bits = get_max_bits(a);
		while (bits < max_bits)
		{
			process_passes(a, b, ops_count, bits);
			bits++;
		}
	}
}
