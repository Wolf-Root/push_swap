/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:34:55 by yaboualk          #+#    #+#             */
/*   Updated: 2026/12/17 18:21:34 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

int	handle_ops(const char *ops, t_stack *a, t_stack *b)
{
	if (!ft_strcmp(ops, "sa"))
		return (sa(a, NULL), 1);
	if (!ft_strcmp(ops, "sb"))
		return (sb(b, NULL), 1);
	if (!ft_strcmp(ops, "ss"))
		return (ss(a, b, NULL), 1);
	if (!ft_strcmp(ops, "pa"))
		return (pa(a, b, NULL), 1);
	if (!ft_strcmp(ops, "pb"))
		return (pb(a, b, NULL), 1);
	if (!ft_strcmp(ops, "ra"))
		return (ra(a, NULL), 1);
	if (!ft_strcmp(ops, "rb"))
		return (rb(b, NULL), 1);
	if (!ft_strcmp(ops, "rr"))
		return (rr(a, b, NULL), 1);
	if (!ft_strcmp(ops, "rra"))
		return (rra(a, NULL), 1);
	if (!ft_strcmp(ops, "rrb"))
		return (rrb(b, NULL), 1);
	if (!ft_strcmp(ops, "rrr"))
		return (rrr(a, b, NULL), 1);
	return (0);
}

int	ft_read(t_stack *a, t_stack *b)
{
	char	*buffer;
	ssize_t	bytes_read;
	size_t	i;

	i = 0;
	buffer = (char *) malloc(sizeof(char) * 4);
	if (!buffer)
		return (0);
	while (1)
	{
		bytes_read = read(0, &buffer[i], 1);
		if (bytes_read <= 0)
			break ;
		if (buffer[i] == '\n')
		{
			buffer[i] = '\0';
			i = 0;
			if (!handle_ops(buffer, a, b))
				break ;
		}
		else if (++i > 3)
			break ;
	}
	free(buffer);
	return (bytes_read == 0 && i == 0);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;

	if (argc < 2)
		return (0);
	ft_initialize(&a, &b, NULL, NULL);
	if (parse_args(argc, argv, NULL, &a) && ft_read(&a, &b))
	{
		if (is_sorted(a) && b.size == 0)
			write(1, "OK\n", 3);
		else
			write(1, "KO\n", 3);
	}
	else
	{
		ft_printf("Error\n");
		free_stacks(&a, &b);
		return (1);
	}
	free_stacks(&a, &b);
	return (0);
}
