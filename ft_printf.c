/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 20:23:09 by mvignes           #+#    #+#             */
/*   Updated: 2026/03/02 21:58:39 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/*
normal;
1. %c = simple caratectaire
2. %s = chaine de carataire
3. %p = pointeur
4. %d = decimal
5. %i = entier
6. %u = unsigned decimal
7. %x = hexadecimal (base 16) min
8. %X = hexadecimal (base 16) MAJ
9. %% = en poucentage

flags;
1. #
2. ' '
3. +
*/
int	ft_condition(char formati, va_list *args)
{
	int	calcul;

	calcul = 0;
	if (formati == 'c')
		calcul += ft_putchar_printf(va_arg(*args, int));
	else if (formati == 's')
		calcul += ft_putstr_printf(va_arg(*args, char *));
	else if (formati == 'p')
		calcul += ft_pointeur(va_arg(*args, uintptr_t), "0123456789abcdef");
	else if (formati == 'd' || formati == 'i')
		calcul += ft_putnbr_printf(va_arg(*args, int), "0123456789");
	else if (formati == 'u')
		calcul += ft_putnbr_printf(va_arg(*args, unsigned int), "0123456789");
	else if (formati == 'x')
		calcul += ft_putnbr_printf(va_arg(*args, unsigned int),
				"0123456789abcdef");
	else if (formati == 'X')
		calcul += ft_putnbr_printf(va_arg(*args, unsigned int),
				"0123456789ABCDEF");
	else if (formati == '%')
		calcul += ft_putchar_printf('%');
	return (calcul);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		total;
	int		i;

	va_start(args, format);
	i = 0;
	total = 0;
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			total += ft_condition(format[i + 1], &args);
			i++;
		}
		else
			total += write(1, &format[i], 1);
		i++;
	}
	va_end(args);
	return (total);
}
/* 
int	main(void)
{
	int	num;
	int	res;
	char	*test = NULL;

	
	printf("\n\n1.%%c\n\n2.%%s\n\n3.%%p\n\n4.%%d\n\n5.%%i\n\n6.%%u\n\n7.%%x\n\n8.%%X\n\n9.%%%%\n\n				SELECT NUM  : ");
	scanf("%d", &num);
			printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
	if (num == 1)
	{
		printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("%c   %c   %c   %c   %c   %c   %c   %c", 0, -15, 15, 155, 227, 255, -155, 355);
		printf("\n\n RESULT : %d", res);
		printf("\033[00m \033[35;1m");
		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("%c   %c   %c   %c   %c   %c   %c   %c", 0, -15, 15, 155, 227, 255, -155, 355);
		printf("\n\n RESULT : %d", res);
				printf("\n\n\n\n\n\n");

	}
	if (num == 2)
	{
				printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("%s   %s   %s   %s   %s   %s   %s", "0", test, "test", "fonction", "\0", "voyons", "n");
		printf("\n\n RESULT : %d", res);
				printf("\033[00m \033[35;1m");
		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("%s   %s   %s   %s   %s   %s   %s", "0", test, "test", "fonction", "\0", "voyons", "n");
		printf("\n\n RESULT : %d", res);
				printf("\n\n\n\n\n\n");

	}
	if (num == 3)
	{
						printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("%p   %p", (void*)LONG_MAX, (void*)LONG_MIN);
		printf("\n\n RESULT : %d", res);
					printf("\033[00m \033[35;1m");
 		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("%p   %p", (void*)LONG_MAX, (void*)LONG_MIN);
		printf("\n\n RESULT : %d", res);
		printf("\n\n\n\n\n\n");
	}
	if (num == 4)
	{
							printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("%d   %d   %d   %d   %d   %d   %d   %d   %d   %d   %d   %d   %d   %d", 2147483647, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -2147483647);
		printf("\n\n RESULT : %d", res);
			printf("\033[00m \033[35;1m");
		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("%d   %d   %d   %d   %d   %d   %d   %d   %d   %d   %d   %d   %d   %d", 2147483647, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -2147483647);
		printf("\n\n RESULT : %d", res);
		printf("\n\n\n\n\n\n");
	}
	if (num == 5)
	{
						printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("%i   %i   %i   %i   %i   %i   %i   %i   %i   %i   %i   %i   %i   %i", 2147483647, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -2147483647);
		printf("\n\n RESULT : %d", res);
			printf("\033[00m \033[35;1m");
		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("%i   %i   %i   %i   %i   %i   %i   %i   %i   %i   %i   %i   %i   %i", 2147483647, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -2147483647);
		printf("\n\n RESULT : %d", res);
		printf("\n\n\n\n\n\n");
	}
	if (num == 6)
	{
			{
							printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("%u   %u   %u   %u   %u   %u   %u   %u   %u   %u   %u   %u   %u   %u", 2147483647, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -2147483647);
		printf("\n\n RESULT : %d", res);
			printf("\033[00m \033[35;1m");
		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("%u   %u   %u   %u   %u   %u   %u   %u   %u   %u   %u   %u   %u   %u", 2147483647, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -2147483647);
		printf("\n\n RESULT : %d", res);
		printf("\n\n\n\n\n\n");
	}
	}
	if (num == 7)
	{
									printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("%x   %x   %x   %x   %x   %x   %x   %x   %x   %x   %x   %x   %x   %x", 429496729, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -429496729);
		printf("\n\n RESULT : %d", res);
			printf("\033[00m \033[35;1m");
		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("%x   %x   %x   %x   %x   %x   %x   %x   %x   %x   %x   %x   %x   %x", 429496729, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -429496729);
		printf("\n\n RESULT : %d", res);
		printf("\n\n\n\n\n\n");
	}
	if (num == 8)
	{
									printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("%X   %X   %X   %X   %X   %X   %X   %X   %X   %x   %X   %X   %X   %X", 429496729, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -429496729);
		printf("\n\n RESULT : %d", res);
			printf("\033[00m \033[35;1m");
		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("%X   %X   %X   %X   %X   %X   %X   %X   %X   %x   %X   %X   %X   %X", 429496729, 2555555, 21, 2, 0 -1, -9, -10, -11, -14, -15, -16, -99, -5545454, -429496729);
		printf("\n\n RESULT : %d", res);
		printf("\n\n\n\n\n\n");
	}
	if (num == 9)
		{
									printf("\033[0;32m");
		printf ("\n\n\n				 PRINTF\n\n");
		res = printf("  %%  %%  %%  ");
		printf("\n\n RESULT : %d", res);
			printf("\033[00m \033[35;1m");
		printf("\n\n\n\n\n				FT_PRINTF\n\n");
		res = ft_printf("  %%  %%  %%  ");
		printf("\n\n RESULT : %d", res);
		printf("\n\n\n\n\n\n");
	}
}
 */