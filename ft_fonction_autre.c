/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fonction_autre.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 09:15:07 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/18 22:51:30 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

int	ft_putnbr_base_x(int nb, char *base)
{
	int	len;
	int i;

	i = 0;
	len = ft_strlen(base);
	if (nb == 0)
		return (write(1, &base[0], 1), i);
	if (nb >= len)
		ft_putnbr_base_x(nb / len, base);
	i += ft_putchar_printf(base[nb % len]);
	return (i);
}
/* size_t	ft_putnbr_base_x(int i , const char *base)
{
	if (i < ft_strlen(base))
		return (write(1, &base[i], 1));
	return (put_nb_x(i / ft_strlen(base), base) + put_nb_x(i % ft_strlen(base),
			base));
} */