/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:13:15 by yaboualk          #+#    #+#             */
/*   Updated: 2026/11/28 18:56:51 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

// Include the headers.
# include <unistd.h> // For `read` and `write`.
# include <stdlib.h> // For `malloc`, `free` and `exit`.
# include <stddef.h> // For size_t.

// Types
typedef unsigned int	t_bool;
typedef struct s_strategy
{
	t_bool	simple;
	t_bool	medium;
	t_bool	complex;
	t_bool	adaptive;
	t_bool	bench;
}	t_strategy;

// Functions prototypes.
int	parse_args(int argc, char **argv, t_strategy *strategy);
int	ft_strcmp(const char *s1, const char *s2);
int	ft_atoi(const char *s);

#endif