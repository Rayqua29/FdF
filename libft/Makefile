# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/11/08 16:34:04 by rjacq             #+#    #+#              #
#    Updated: 2024/02/08 13:03:38 by rjacq            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

BONUS := lstadd_back_bonus lstadd_front_bonus lstclear_bonus lstdelone_bonus lstiter_bonus lstlast_bonus lstmap_bonus lstnew_bonus lstsize_bonus
SRCS := atoi bzero calloc isalnum isalpha isascii isdigit isprint itoa  memchr memcmp memcpy memmove memset putchar_fd putendl_fd putnbr_fd \
		putstr_fd split strchr strdup striteri strjoin strlcat strlcpy strlen strmapi strncmp strnstr strrchr strtrim substr tolower toupper
GSRC := ./gnl/get_next_line
BOBJS = $(BONUS:%=ft_%.o)
OBJS = $(SRCS:%=ft_%.o)
GOBJS = $(GSRC:%=%.o)
FLAGS = -Wall -Wextra -Werror
INCS = libft.h ./gnl/get_next_line.h
NAME = libft.a

all: $(NAME)

$(NAME): $(GOBJS) $(OBJS)

bonus: $(BOBJS)

%.o: %.c $(INCS)
	cc $(FLAGS) -o $@ -c $< -I.
	ar -rc $(NAME) $@

.PHONY: all clean fclean re bonus

clean:
	rm -f $(OBJS) $(BOBJS) $(GOBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
