/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fonction_autre.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 09:15:07 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/18 15:58:10 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libftprintf.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

size_t	ft_putnbr_base_x(long i , const char *base)
{
	int len;

	len = ft_strlen(base);
	if (i < len)
		return (write(1, &base[i], 1));
	return (ft_putnbr_base_x(i / len, base) + ft_putnbr_base_x(i % len, base));
}



/* size_t	ft_putnbr_base_x(int i , const char *base)
{
	if (i < ft_strlen(base))
		return (write(1, &base[i], 1));
	return (put_nb_x(i / ft_strlen(base), base) + put_nb_x(i % ft_strlen(base),
			base));
} */