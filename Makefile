# *************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#   Makefile                                            :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#   By: jurdiale <jurdiale@student.42malaga.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#   Created: 2026/05/07 12:00:00 by jurdiale           #+#    #+#              #
#   Updated: 2026/05/07 12:00:00 by jurdiale          ###   ########.fr        #
#                                                                              #
# *************************************************************************** #

NAME		= libgnl.a
NAME_BONUS	= libgnl_bonus.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
AR			= ar rcs
RM			= rm -f

SRCS		= get_next_line.c \
			  get_next_line_utils.c

SRCS_BONUS	= get_next_line_bonus.c \
			  get_next_line_utils_bonus.c

OBJS		= $(SRCS:.c=.o)
OBJS_BONUS	= $(SRCS_BONUS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(OBJS_BONUS)
	$(AR) $(NAME_BONUS) $(OBJS_BONUS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(OBJS_BONUS)

fclean: clean
	$(RM) $(NAME) $(NAME_BONUS)

re: fclean all

