/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_int.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:02:38 by yaboualk          #+#    #+#             */
/*   Updated: 2026/11/30 14:39:43 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static int	get_sign(const char *s, int *i);
static int	in_range(long n, int sign);
int	parse_int(const char *s, int *out);
int	has_duplicate(int *arr, int size);
