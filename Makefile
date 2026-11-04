# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/21 20:38:22 by zshkukan          #+#    #+#              #
#    Updated: 2026/11/05 01:36:26 by zshkukan         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC = main.c handle_map.c check_content_map.c playable_map.c \
      start_mlx.c play_map.c error_so_long.c free_helpers.c handle_key.c

OBJ_DIR = obj
OBJ = $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

INC_DIR = include
LIBFT_DIR = $(INC_DIR)/libft
MLX_DIR = $(INC_DIR)/minilibx-linux

LIBFT = $(LIBFT_DIR)/libft.a
MLX = $(MLX_DIR)/libmlx.a

INCLUDES = -I$(LIBFT_DIR) -I$(MLX_DIR)

# Colors
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
CYAN = \033[0;36m
RESET = \033[0m

all: $(NAME)

$(NAME): $(MLX) $(LIBFT) $(OBJ)
	@printf "$(BLUE)🔗 Linking $(NAME)...$(RESET)\n"
	@$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX) -lX11 -lXext -lm -o $(NAME)
	@printf "$(GREEN)✓ $(NAME) created successfully!$(RESET)\n"

$(OBJ_DIR):
	@printf "$(YELLOW)📁 Creating object directory...$(RESET)\n"
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@printf "$(CYAN)⚙ Compiling $<...$(RESET)\n"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	@printf "$(YELLOW)📦 Building Libft...$(RESET)\n"
	@$(MAKE) --no-print-directory --silent -C $(LIBFT_DIR)
	@printf "$(GREEN)✓ Libft built successfully!$(RESET)\n"

$(MLX):
	@printf "$(YELLOW)📦 Building MiniLibX...$(RESET)\n"
	@$(MAKE) --no-print-directory --silent -C $(MLX_DIR)
	@printf "$(GREEN)✓ MiniLibX built successfully!$(RESET)\n"

clean:
	@printf "$(YELLOW)🧹 Cleaning object files...$(RESET)\n"
	@rm -rf $(OBJ_DIR)
	@$(MAKE) --no-print-directory --silent -C $(LIBFT_DIR) clean
	@$(MAKE) --no-print-directory --silent -C $(MLX_DIR) clean
	@printf "$(GREEN)✓ Clean completed!$(RESET)\n"

fclean: clean
	@printf "$(YELLOW)🗑 Removing executable...$(RESET)\n"
	@rm -f $(NAME)
	@$(MAKE) --no-print-directory --silent -C $(LIBFT_DIR) fclean
	@printf "$(GREEN)✓ Full clean completed!$(RESET)\n"

re:
	@printf "$(BLUE)♻ Rebuilding $(NAME)...$(RESET)\n"
	@$(MAKE) --no-print-directory fclean
	@$(MAKE) --no-print-directory all

.PHONY: all clean fclean re
