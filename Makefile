# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/16 09:43:15 by gdelvign          #+#    #+#              #
#    Updated: 2024/01/19 17:31:43 by gdelvign         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# **************************************************************************** #
# 							Name of the executable							   #
# **************************************************************************** #

NAME = fdf

# **************************************************************************** #
# 								  File paths								   #
# **************************************************************************** #

LFT_PATH 	= ./libft/
MLX_PATH 	= ./mlx/
INCLUDES 	= ./includes/
SRCDIR		= ./src/
BUILD_DIR  	= ./.build/

# **************************************************************************** #
# 							  Librairies needed								   #
# **************************************************************************** #

LIBFT = libft.a
MLX   = libmlx.a

# **************************************************************************** #
# 							  	Source files								   #
# **************************************************************************** #

SRC = 	$(addprefix $(SRCDIR), \
		main.c \
		fdf_init.c \
		map_init.c \
		parse_file.c \
		error.c \
		utils.c \
		utils2.c \
		create_img.c \
		handle_events.c \
		color.c \
		geometry.c \
		geometry2.c \
		draw.c \
		)

# **************************************************************************** #
# 							  	Object files								   #
# **************************************************************************** #

OBJS = $(SRC:$(SRCDIR)%.c=$(BUILD_DIR)%.o)
DEPS = $(OBJS:.o=.d)

# **************************************************************************** #
# 							  Compilation flags								   #
# **************************************************************************** #

CC = gcc
CFLAGS = -Wall -Wextra -Werror -O0 -ggdb3 # -O3 -fsanitize=address
LFLAGS = -lm -lft -lmlx -framework OpenGL -framework AppKit
DEP_FLAGS = -MMD -MP

# **************************************************************************** #
# 							  	   Colors	    							   #
# **************************************************************************** #

GREEN = \033[0;32m
CYAN = \033[36;1m
YELLOW	= \033[33;1m
WHITE = \033[0m

# **************************************************************************** #
# 							  	   Rules	    							   #
# **************************************************************************** #

all: $(NAME)

-include $(DEPS)
$(NAME): $(OBJS) $(LFT_PATH)$(LIBFT) $(MLX_PATH)$(MLX)
	@echo "\n$(CYAN)Generating project executable...$(WHITE)"
	@$(CC) $(CFLAGS) $(LFLAGS) $(OBJS) -L $(LFT_PATH) -L $(MLX_PATH) -o $(NAME)
	@echo "$(GREEN)Compilation successful!$(WHITE)\n"

$(BUILD_DIR)%.o: $(SRCDIR)%.c
	@mkdir -p $(BUILD_DIR)
	@$(CC) $(CFLAGS) $(DEP_FLAGS) -I $(INCLUDES) -c $< -o $@

$(LFT_PATH)$(LIBFT):
	@echo "\n$(CYAN)Generating Libft...$(WHITE)"
	@make -C $(LFT_PATH)
	@echo "$(GREEN)Libft created!$(WHITE)\n"

$(MLX_PATH)$(MLX):
	@echo "\n$(CYAN)Generating MiniLibX...$(WHITE)"
	@make -C $(MLX_PATH)
	@echo "$(GREEN)MiniLibX created!$(WHITE)\n"

bonus: all

clean: 
	@echo "\n$(CYAN)Deleting object files...$(WHITE)"
	@make clean -C $(LFT_PATH)
	@rm -rf $(BUILD_DIR)
	@find $(MLX_PATH) -name "*.o" -type f -delete
	@echo "$(GREEN)Object files were deleted.$(WHITE)"

fclean: clean
	@echo "\n$(CYAN)Cleaning all...$(WHITE)"
	@rm -f $(NAME)
	@make fclean -C $(LFT_PATH)
	@make clean -C $(MLX_PATH)
	@echo "$(GREEN)$(NAME) was deleted.$(WHITE)\n"

re: fclean all

rebonus: fclean bonus

.PHONY: all bonus clean fclean re rebonus