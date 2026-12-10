/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nice.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 14:47:20 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/10 15:08:01 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include <stdlib.h>
#include <stdio.h>

static int ft_filler(char *buff, int n)
{
    int i ;

    i = 0;
    while (n > 0)
    {
        buff[i] = n % 2 + '0';
        n /= 2;
        i++;
    }
    buff[i] = '\0';
    return (i);
}

int main ()
{
    int n;
    char *buff;
    
    n = 5;
    buff = malloc((sizeof(n) * 8) + 1);
    int last = ft_filler(buff, n);
    printf("buff = %s\n", buff);
    printf("last = %d\n", last);
    free(buff);
    return 0;
}