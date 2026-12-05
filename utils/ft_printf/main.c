
#include "ft_printf.h"
#include <stdio.h>
#include <limits.h>

int	main(void)
{
	int	a;
	int	b;

	printf("\n===== ORIGINAL PRINTF =====\n");
	a = printf("Char: %c\n", 'A');
	printf("String: %s\n", "Hello 42");
	printf("Pointer: %p\n", (void *)&a);
	printf("Decimal: %d\n", -42);
	printf("Integer: %i\n", 42);
	printf("Unsigned: %u\n", UINT_MAX);
	printf("Hex lowercase: %x\n", 255);
	printf("Hex uppercase: %X\n", 255);
	printf("Percent: %%\n");
	printf("INT_MAX: %d\n", INT_MAX);
	printf("INT_MIN: %d\n", INT_MIN);

	printf("\n===== YOUR FT_PRINTF =====\n");
	b = ft_printf("Char: %c\n", 'A');
	ft_printf("String: %s\n", "Hello 42");
	ft_printf("Pointer: %p\n", (void *)&a);
	ft_printf("Decimal: %d\n", -42);
	ft_printf("Integer: %i\n", 42);
	ft_printf("Unsigned: %u\n", UINT_MAX);
	ft_printf("Hex lowercase: %x\n", 255);
	ft_printf("Hex uppercase: %X\n", 255);
	ft_printf("Percent: %%\n");
	ft_printf("INT_MAX: %d\n", INT_MAX);
	ft_printf("INT_MIN: %d\n", INT_MIN);

	printf("\n===== RETURN VALUES =====\n");
	printf("printf: %d\n", a);
	printf("ft_printf: %d\n", b);

	return (0);
}
