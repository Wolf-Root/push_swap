/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nice.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:47:20 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/10 19:49:35 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include <stdlib.h>
#include <stdio.h>

static int msx_bit(int n)
{
    int i;

    i = 0;
    while (n > 0)
    {
        n /= 2;
        i++;
    }
    
    return (i);
}
int main ()
{
    int n;
    char *buff;

    
    n = 2000000000;
    buff = malloc((sizeof(n) * 8) + 1);

    int max_bits = ft_filler(buff, n);
    
    printf("buff = %s\n", buff);
    printf("MAX BITS = %d\n", max_bits);
    free(buff);
    return 0;
}