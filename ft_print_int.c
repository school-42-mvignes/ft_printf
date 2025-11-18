/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_int.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 22:51:01 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/18 22:51:17 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

int	ft_putnbr_printf(int n)
{
	int	i;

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

int	ft_putnbr_unsigned_printf(unsigned int nb)
{
	int i;

	i = 0;
	if (nb > 9)
		i += ft_putnbr_unsigned_printf(nb / 10);
	i += ft_putchar_printf(nb % 10 + '0');
	return (i);
}