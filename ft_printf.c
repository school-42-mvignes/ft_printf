/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 20:23:09 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/18 16:25:44 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

/* int	ft_verif(char c)
{
	int i;
	char	*str;

	i = 0;
	str = "cspdiuxX%";
	while (str[i])
	{
		if (c == str[i])
			return (1);
	}
	return (0);
} */

size_t	ft_condition(char formati, va_list args)
{
	int	total;

	total = 0;
	// if (!ft_verif(formati))
	// 	return (0);
	if (formati == 'c')
	{
		total += ft_putchar_printf(va_arg(args, int));
	}
	else if (formati == 's')
		total += ft_putstr_printf(va_arg(args, char *));
	// else if (formati == 'p')
	// 	total += ft_putstr_printf(&args); // a voir
	else if (formati == 'd' || formati == 'i')
		total += ft_putnbr_printf(va_arg(args, int));
	else if (formati == 'u')
		total += ft_putnbr_unsigned_printf(va_arg(args, unsigned int));
	else if (formati == 'x')
		total += ft_putnbr_base_x(va_arg(args, long), "0123456789abcdef");
	else if (formati == 'X')
		total += ft_putnbr_base_x(va_arg(args, long), "0123456789ABCDEF");
	 	// else if (formati == '%')
		// 	; // passer en int, puis mettre en poncentage (/100);
	return (total);
}

int	ft_printf(const char *format, ...)
{
	int		i;
	size_t	total;
	va_list	args;

	i = 0;
	total = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
 			total += ft_condition(format[i + 1], args);
			i += 2;
		}
		else
			total += ft_putchar_printf(format[i++]);
	}
	va_end(args);
	printf("%zu", total);
	return (total);
}

int	main(void)
{
	char	*a;
	char	*b;
	char	*c;
	char	*d;
	char	*e;
	char	*f;
	char	*g;
	char	h;
	int	ici;
	unsigned int	la;
	int	bcp;
	int bcp2;
	
	ici = 42;
	la = -42;
	bcp = 4000;
	bcp2 = -4000;
	a = "hello";
	b = "printf";
	c = "me";
	d = "fais";
	e = "un";
	f = "peu";
	g = "chier";
	h = '!';

	printf("\n/////printf/////\n");
	printf ("%s", a);
	printf ("%s", b);
	printf ("%s", c);
	printf ("%s", d);
	printf ("%s", e);
	printf ("%s", f);
	printf ("%s", g);
	printf ("%c", h);
	printf("/ / / /");
	printf("%i/", ici);
	printf("%i/", la);
	printf("%u/", bcp);
	printf("%u/", bcp2);
	printf("\n/////ft_printf/////\n");
	ft_printf ("%s", a);
	ft_printf ("%s", b);
	ft_printf ("%s", c);
	ft_printf ("%s", d);
	ft_printf ("%s", e);
	ft_printf ("%s", f);
	ft_printf ("%s", g);
	ft_printf ("%c", h);
	ft_printf("/ / / /");
	ft_printf("%i/", ici);
	ft_printf("%i/", la);
	ft_printf("%u/", bcp);
	ft_printf("%u/", bcp2);
}

















/* int	main(int argc, char const *argv[])
{
	int	i;

	i = 0;
	while (argc > i)
	{
		printf("%s\n", "test");
		printf("%s\n", "----------") ft_printf("%s", "test");
		i++;
	}
	return (0);
} */

/*
normal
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
/* int	main(void)
{
	void	*ptrnull;
	void	*str;

	ptrnull = NULL;
	str = "42";
	printf("--- Comparatif printf | ft_printf\n");
	printf("Count = %i | %i\n\n", printf("%c\n", 'a'), ft_printf("%c\n", 'a'));
	printf("Count = %i | %i\n\n", printf("%s\n", "ft"), ft_printf("%s\n","ft"));
	printf("Count = %i | %i\n\n", printf("%s\n", (char *) NULL), ft_printf("%s\n", (char *) NULL));
	printf("Count = %i | %i\n\n", printf("%p\n", ptrnull), ft_printf("%p\n", ptrnull));
	printf("Count = %i | %i\n\n", printf("%p\n", str), ft_printf("%p\n", str));
	printf("Count = %i | %i\n\n", printf("%i\n", -42), ft_printf("%i\n", -42));
	printf("Count = %i | %i\n\n", printf("%u\n", 42), ft_printf("%u\n", 42));
	printf("Count = %i | %i\n\n", printf("%x\n", 42), ft_printf("%x\n", 42));
	printf("Count = %i | %i\n\n", printf("%X\n", 42), ft_printf("%X\n", 42));
	printf("Count = %i | %i\n\n", printf("%%\n"), ft_printf("%%\n"));
	return (0);
} */