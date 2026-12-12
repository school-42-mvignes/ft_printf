/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 21:30:22 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/19 15:12:04 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# include <limits.h>
# include <stdarg.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

// ft_printf.c
int	ft_printf(const char *format, ...);
int	ft_condition(char formati, va_list *args);

// ft_print_char.c
int	ft_putchar_printf(char c);
int	ft_putstr_printf(char *s);

// ft_print_int.c
int	ft_putnbr_printf(long long nb, char *base);
int	ft_pointeur(uintptr_t p, char *base);
int	ft_pointer_printf(unsigned long nb, char *base);

// ft_size
int	ft_strlen(const char *str);
int	ft_strlenint(long n);

#endif
