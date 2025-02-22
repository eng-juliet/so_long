# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jhaddadi <jhaddadi@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/22 11:44:13 by jhaddadi          #+#    #+#              #
#    Updated: 2025/02/22 11:08:41 by jhaddadi         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long
SRC = main.c draw_map.c fill_map.c check.c valid_path.c window.c
OBJ = $(SRC:.c=.o)
INCLUDES = -I/usr/include -Imlx -Ilibft
MLX_FLAGS = -Lmlx -lmlx -L/usr/lib/X11 -lXext -lX11
LIBFT = libft/libft.a

CC = cc
CFLAGS = -Wall -Wextra -Werror -g

all: $(LIBFT) $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ) $(MLX_FLAGS) -Llibft -lft

$(LIBFT):
	make -C libft

$(OBJ): %.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $< $(INCLUDES)

clean:
	rm -f $(OBJ)
	make clean -C libft

fclean: clean
	make fclean -C libft
	rm -f $(NAME)

re : fclean all

.PHONY: all libft clean fclean re

