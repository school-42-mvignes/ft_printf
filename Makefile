# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/17 14:32:46 by mvignes           #+#    #+#              #
#    Updated: 2025/11/18 08:58:54 by mvignes          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS= ft_printf.c\
	  ft_fonctionc.c\
	   
	  

NAME   	= libftprintf.a
INC		= libftprintf.h
CC     	= cc -Wall -Wextra -Werror

RM		= rm -f
OBJS	  = $(SRCS:.c=.o)

%.o: %.c $(INC)
	$(CC) -I $(INC) -c $< -o $@ 

all: $(NAME)

$(NAME): $(OBJS) $(INC)
	ar rcs $(NAME) $(OBJS)

clean:
	$(RM) $(OBJS) $(OBJS_BONUS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus
