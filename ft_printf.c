/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 20:23:09 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/18 22:57:45 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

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
int	ft_condition(char formati, va_list args)
{
	int	calcul;

	calcul = 0;
	if (formati == 'c')
		calcul += ft_putchar_printf(va_arg(args, int));
	else if (formati == 's')
		calcul += ft_putstr_printf(va_arg(args, char *));
	// else if (formati == 'p')
	// 	total += ft_putstr_printf(&args); // a voir
	else if (formati == 'd' || formati == 'i')
		calcul += ft_putnbr_printf(va_arg(args, int));
	else if (formati == 'u')
		calcul += ft_putnbr_unsigned_printf(va_arg(args, unsigned int));
	else if (formati == 'x')
		calcul += ft_putnbr_base_x(va_arg(args, long), "0123456789abcdef");
	else if (formati == 'X')
		calcul += ft_putnbr_base_x(va_arg(args, long), "0123456789ABCDEF");
	else if (formati == '%')
		calcul += write(1, '%', 1);
	return (calcul);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		total;

	int i; // Avancer dans la string
	int j; // Retirer le %
	va_start(args, format);
	i = 0;
	j = 0;
	total = 0;
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			total += ft_condition(format[i + 1], args);
			i++;
			j++;
		}
		else
			total += write(1, &format[i], 1);
		i++;
	}
	va_end(args);
	printf("%d", total - j);
	return (total);
}

/* int main(void)
{
	ft_printf("0123456789");
	ft_printf("0123456789");
	ft_printf("0123456789");
	ft_printf("123456789");
} */

/* int	main(void)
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
	printf("%d/", bcp);
	printf("%d/", bcp2);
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
	ft_printf("%d/", bcp);
	ft_printf("%d/", bcp2);

	printf("\n\n\n\n\n");
	int total_int = (ft_strlenint(ici) + ft_strlenint(la) + ft_strlenint(bcp)
			+ ft_strlenint(bcp2));
	int total_char = (ft_strlen(a) + ft_strlen(b) + ft_strlen(c) + ft_strlen(d)
			+ ft_strlen(e) + ft_strlen(f) + ft_strlen(g));
	int total_reel = (total_int + total_char);
	printf("total int :");
	printf("%d\n",total_int);
	printf("total char :");
	printf("%d\n",total_char);
	printf("total reel :");
	printf("%d\n",total_reel);
} */

/* int	main(void)
{
	void	*ptrnull;
	void	*str;

	ptrnull = NULL;
	str = "42";
	printf("--- Comparatif printf | ft_printf\n");
	printf("Count = %i | %i\n\n", printf("%c\n", 'a'), ft_printf("%c\n", 'a'));
	printf("Count = %i | %i\n\n", printf("%s\n", "ft"), ft_printf("%s\n","ft"));
	printf("Count = %i | %i\n\n", printf("%s\n", (char *) NULL),
		ft_printf("%s\n", (char *) NULL));
	printf("Count = %i | %i\n\n", printf("%p\n", ptrnull), ft_printf("%p\n",
			ptrnull));
	printf("Count = %i | %i\n\n", printf("%p\n", str), ft_printf("%p\n", str));
	printf("Count = %i | %i\n\n", printf("%i\n", -42), ft_printf("%i\n", -42));
	printf("Count = %i | %i\n\n", printf("%u\n", 42), ft_printf("%u\n", 42));
	printf("Count = %i | %i\n\n", printf("%x\n", 42), ft_printf("%x\n", 42));
	printf("Count = %i | %i\n\n", printf("%X\n", 42), ft_printf("%X\n", 42));
	printf("Count = %i | %i\n\n", printf("%%\n"), ft_printf("%%\n"));
	return (0);
} */