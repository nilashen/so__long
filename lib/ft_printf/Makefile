# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/25 14:10:58 by nashena           #+#    #+#              #
#    Updated: 2025/03/28 16:31:20 by nashena          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME := libftprintf.a
HEADER := ft_printf.h
CC := cc
CFLAGS := -Wall -Wextra -Werror
Ar := ar
SRC := ft_print_hex \
		ft_print_num \
		ft_print_ptr \
		ft_print_us \
		ft_printf \
		ft_putchar \
		ft_putstr \

SRCS := $(addsuffix .c, $(SRC))
OBJS := $(addsuffix .o, $(SRC))

.c.o: $(SRCS)
	$(CC) $(CFLAGS) -c -o $@ $<

$(NAME): $(OBJS)
	$(AR) rcs  $@ $^

all: $(NAME)

clean: 
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: clean all

.PHONY: all clean fclean re	
		