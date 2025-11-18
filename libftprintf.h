/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libftprintf.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 21:30:22 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/18 22:13:07 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_PRINTF_H
# define LIBFT_PRINTF_H
# include <stdarg.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

int		ft_printf(const char *format, ...);
int	ft_putchar_printf(char c);
int	ft_putstr_printf(char *s);
int	ft_putnbr_printf(int n);
int	ft_putnbr_unsigned_printf(unsigned int nb);
int	ft_putcharpointer_printf(char c);
int	ft_strlen(const char *str);
int	ft_putnbr_base_x(int nb, char *base);
int	ft_condition(char formati, va_list args);
int		ft_printf(const char *format, ...);

 int	ft_strlenint(long n);


#endif
