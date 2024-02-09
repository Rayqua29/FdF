# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/11/08 16:34:04 by rjacq             #+#    #+#              #
#    Updated: 2024/02/09 15:44:08 by rjacq            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS := fdf init_vars destroy utils
OBJS = $(SRCS:%=%.o)
FLAGS = -Wall -Wextra -Werror
INCS = fdf.h
NAME = fdf

all: mlibft mlx $(NAME)

$(NAME): $(OBJS) $(INCS) ./libft/libft.a ./mlx_linux/libmlx.a
	cc $(OBJS) -Lmlx_linux -lmlx_Linux -L/usr/lib -Imlx_linux -lXext -lX11 -lm -lz -o $(NAME) ./libft/libft.a ./mlx_linux/libmlx.a

%.o: %.c $(INCS) Makefile
	cc $(FLAGS) -I/usr/include -Imlx_linux -c $< -o $@

.PHONY: all clean fclean re mlibft mlx norm

norm:
	norminette fdf.c init_vars.c destroy.c utils.c fdf.h ./libft

mlibft:
	make -C ./libft all bonus

mlx :
	make -C ./mlx_linux

clean: 
	make -C ./libft clean
	make -C ./mlx_linux clean
	rm -f $(OBJS)

fclean: clean
	rm -f ./libft/libft.a
	rm -f ./mlx_linux/libmlx.a
	rm -f ./mlx_linux/libmlx_Linux.a
	rm -f $(NAME)

re: fclean all

