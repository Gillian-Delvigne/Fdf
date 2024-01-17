# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/16 09:43:15 by gdelvign          #+#    #+#              #
#    Updated: 2024/01/17 10:31:14 by gdelvign         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# **************************************************************************** #
# 							Name of the executable							   #
# **************************************************************************** #

NAME = fdf

# **************************************************************************** #
# 								  File paths								   #
# **************************************************************************** #

LFT_PATH = libft/
MLX_PATH = mlx/
INCLUDES = includes/
SRCDIR 	 = src/
OBJDIR 	 = objs/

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

OBJ = $(SRC:$(SRCDIR)%.c=$(OBJDIR)%.o)
# Dependency files
DEP = $(OBJ:.o=.d)
# Include the dependency files

# **************************************************************************** #
# 							  Compilation flags								   #
# **************************************************************************** #

CC = gcc
CFLAGS = -Wall -Wextra -Werror -O3# -g -g3 -fsanitize=address
LFLAGS = -lm -lft -lmlx -framework OpenGL -framework AppKit
# Compilation flags for dependency generation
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

all: start_compilation $(NAME) end_compilation

start_compilation:
	@printf "\n$(YELLOW)Compiling...$(WHITE)\n"

end_compilation:
	@printf "$(GREEN)Compilation successful!$(WHITE)\n"

-include $(DEP)
$(NAME): $(OBJ) $(LIBFT) $(MLX)
	@printf "\n$(CYAN)Generating project executable...$(WHITE)\n"
	@$(CC) $(CFLAGS) $(LFLAGS) $(OBJ) -L $(LFT_PATH) -L $(MLX_PATH) -o $(NAME)

$(OBJDIR)%.o: $(SRCDIR)%.c $(MKDIR)
	$(CC) $(CFLAGS) $(DEP_FLAGS) -I $(INCLUDES) -c $< -o $@

$(MKDIR): 
	@mkdir -p $(OBJDIR)

$(LIBFT):
	@printf "\n$(CYAN)Generating Libft...$(WHITE)\n"
	@make -C $(LFT_PATH)
	@printf "$(GREEN)Libft created!$(WHITE)\n"

$(MLX):
	@printf "\n$(CYAN)Generating MiniLibX...$(WHITE)\n"
	@make -C $(MLX_PATH)
	@printf "$(GREEN)MiniLibX created!$(WHITE)\n"

bonus: all

clean: 
	@printf "\n$(CYAN)Deleting object files...$(WHITE)\n"
	@make clean -C $(LFT_PATH)
	@rm -rf $(OBJDIR)
	@find $(MLX_PATH) -name "*.o" -type f -delete
	@printf "$(GREEN)Object files were deleted.$(WHITE)\n"

fclean: clean
	@printf "\n$(CYAN)Cleaning all...$(WHITE)\n"
	@rm -f $(NAME)
	@make fclean -C $(LFT_PATH)
	@make clean -C $(MLX_PATH)
	@printf "$(GREEN)$(NAME) was deleted.$(WHITE)"

re: fclean all

rebonus: fclean bonus

.PHONY: all bonus clean fclean re rebonus