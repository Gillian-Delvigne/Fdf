CC = gcc
FLAGS = -Wall -Wextra -Werror -g -g3 # -fsanitize=address
MLX_DIRECTORY = mlx
NAME = fdf
BONUS = 
LIBRARIES = -lm -L$(MLX_DIRECTORY) -lmlx -framework OpenGL -framework AppKit
INCLUDES = -I/includes -I$(MLX_DIRECTORY)
MINILIBX = $(MLX_DIRECTORY)/libmlx.a

# Source files
LIBFT_SRCS = $(wildcard src/libft/*.c) # WARNING remove/change wildcard before submission
SRC = $(LIBFT_SRCS) src/main.c src/fdf_init.c src/map_init.c src/parse_file.c src/error.c src/utils.c src/utils2.c \
src/create_img.c src/handle_events.c src/color.c src/geometry.c src/geometry2.c src/draw.c

# Object files
OBJS = $(SRC:.c=.o)
BONUS_OBJS = $(BONUS:.c=.o)

# Dependency files
DEP = $(OBJS:.o=.d)

# Compilation flags for dependency generation
DEP_FLAGS = -MMD -MP

GREEN = \033[0;32m
WHITE = \033[0m

# Phony targets
.PHONY: all bonus clean fclean re

# Main targets
all: $(NAME)

$(NAME): $(MINILIBX) $(OBJS)
	@$(CC) $(FLAGS) $(OBJS) $(LIBRARIES) -o $(NAME)
	@echo "$(GREEN)Compilation success !$(WHITE)"

bonus: $(OBJS) $(BONUS_OBJS)
	@$(CC) $(FLAGS) $(OBJS) $(BONUS_OBJS) $(LIBRARIES) -o $(NAME)

# Include the dependency files
-include $(DEP)

# Rule to create object files and their dependencies
.c.o:
	@$(CC) $(FLAGS) $(DEP_FLAGS) -c $< -o $@ $(INCLUDES)

# Rule to make the MINILIBX library
$(MINILIBX):
	@echo "$(NAME): Creating $(MINILIBX)..."
	@$(MAKE) -sC $(MLX_DIRECTORY)

# Cleaning rules
clean: 
	@echo "Deleting object files..."
	@rm -f $(OBJS) $(BONUS_OBJS) $(DEP)
	@find $(MLX_DIRECTORY) -name "*.o" -type f -delete
	@echo "$(GREEN)Object files were deleted.$(WHITE)"

fclean: clean
	@rm -f $(NAME)
	@rm -f $(MINILIBX)
	@echo "$(GREEN)$(NAME) was deleted.$(WHITE)"

re: fclean all