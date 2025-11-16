/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libftprintf.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 21:30:22 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/18 15:56:24 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_PRINTF_H
# define LIBFT_PRINTF_H
# include <stdarg.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

int		ft_printf(const char *format, ...);
size_t	ft_putchar_printf(char c);
size_t	ft_putstr_printf(char *s);
size_t	ft_putnbr_printf(int n);
size_t	ft_putnbr_unsigned_printf(unsigned int nb);
size_t	ft_putcharpointer_printf(char c);
size_t	ft_strlen(const char *str);
size_t	ft_putnbr_base_x(long i , const char *base);
size_t	ft_condition(char formati, va_list args);
int		ft_printf(const char *format, ...);

#endif
