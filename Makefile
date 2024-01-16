# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/16 09:43:15 by gdelvign          #+#    #+#              #
#    Updated: 2024/01/16 20:35:59 by gdelvign         ###   ########.fr        #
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

SRC = 	$(SRCDIR)main.c \
		$(SRCDIR)fdf_init.c \
		$(SRCDIR)map_init.c \
		$(SRCDIR)parse_file.c \
		$(SRCDIR)error.c \
		$(SRCDIR)utils.c \
		$(SRCDIR)utils2.c \
		$(SRCDIR)create_img.c \
		$(SRCDIR)handle_events.c \
		$(SRCDIR)color.c \
		$(SRCDIR)geometry.c \
		$(SRCDIR)geometry2.c \
		$(SRCDIR)draw.c \

# **************************************************************************** #
# 							  	Object files								   #
# **************************************************************************** #

OBJ = $(SRC:$(SRCDIR)%.c=$(OBJDIR)%.o)
# Dependency files
DEP = $(OBJ:.o=.d)
# Include the dependency files
-include $(DEP)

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
	@printf "$(GREEN)Compilation succesfull!$(WHITE)\n"

$(OBJDIR)%.o: $(SRCDIR)%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) $(DEP_FLAGS) -I $(INCLUDES) -c $< -o $@
	
$(NAME): $(OBJ) $(LIBFT) $(MLX)
	@printf "\n$(CYAN)Generating project executable...$(WHITE)\n"
	$(CC) $(CFLAGS) $(LFLAGS) $(OBJ) -L $(LFT_PATH) -L $(MLX_PATH) -o $(NAME)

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