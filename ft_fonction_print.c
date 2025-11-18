/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fonction_print.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 08:26:42 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/18 15:57:39 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

size_t	ft_putchar_printf(char c)
{
	write(1, &c, 1);
	return (1);
}

size_t	ft_putstr_printf(char *s)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		ft_putchar_printf(s[i]);
		i++;
	}
	return (i);
}


size_t	ft_putnbr_printf(int n)
{
	int i;
	
	i = 0;
	if (n == -2147483648)
	{
		i += ft_putstr_printf("-2147483648");
	}
	else if (n < 0)
	{
		ft_putchar_printf('-');
		ft_putnbr_printf(-n);
	}
	else if (n >= 0 && n <= 9)
		i += ft_putchar_printf(n + '0');
	else
	{
		ft_putnbr_printf(n / 10);
		ft_putnbr_printf(n % 10);
	}
	return (i);
}




/* size_t	ft_putnbr_printf(long n)
{
	int	i;

	i = 0;
	if (n < 0)
	{
		i += ft_putchar_printf('-');
		n *= -1;
	}
	if (n >= 0 && n <= 9)
		i += ft_putchar_printf(n + '0');
	else
	{
		ft_putnbr_printf(n / 10);
		ft_putnbr_printf(n % 10);
	}
	return (i);
} */

size_t	ft_putnbr_unsigned_printf(unsigned int nb)
{
	size_t	i;

	i = 0;
	if (nb > 9)
		i += ft_putnbr_unsigned_printf(nb / 10);
	i += ft_putchar_printf(nb % 10 + '0');
	return (i);
}
