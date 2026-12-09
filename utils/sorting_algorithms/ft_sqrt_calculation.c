int ft_calculate_sqrt(int size)
{
    int i;

    i = 1;
    while (i <= size / i)
        i++;
    return (i - 1);
}

