CC = gcc
FLAGS = -Wall -Wextra -Werror -g -g3 # -fsanitize=address
MLX_DIRECTORY = mlx
NAME = fdf
BONUS = 
LIBRARIES = -lm -L$(MLX_DIRECTORY) -lmlx -framework OpenGL -framework AppKit
LIBFT_SRCS = $(wildcard src/libft/*.c) # WARNING remove/change wildcard before submission
INCLUDES = -I/includes -I$(MLX_DIRECTORY)
MINILIBX = $(MLX_DIRECTORY)/libmlx.a
OBJS = $(SRC:.c=.o)
BONUS_OBJS = $(BONUS:.c=.o)
SRC = $(LIBFT_SRCS) src/main.c src/fdf_init.c src/map_init.c src/parse_file.c src/error.c src/utils.c src/utils2.c \
src/create_img.c src/handle_events.c src/color.c src/geometry.c src/geometry2.c src/draw.c
COMPILATION_FLAG := 0
GREEN = \033[0;32m
WHITE = \033[0m

all: $(NAME)

compilation_message:
ifeq ($(COMPILATION_FLAG),0)
	@echo "Compiling..."
	$(eval COMPILATION_FLAG := 1)
endif

$(OBJS): compilation_message

.c.o:
	@$(CC) $(FLAGS) -c $< -o $(<:.c=.o) $(INCLUDES)

$(NAME): $(MINILIBX) $(OBJS)
	@$(CC) $(FLAGS) $(OBJS) $(LIBRARIES) -o $(NAME)
	@echo "$(GREEN)Compilation success !$(WHITE)"

bonus: $(OBJS) $(BONUS_OBJS)
	$(CC) $(FLAGS) $(OBJS) $(BONUS_OBJS) $(LIBRARIES) -o $(NAME)

$(MINILIBX):
	@echo "$(NAME): Creating $(MINILIBX)..."
	@$(MAKE) -sC $(MLX_DIRECTORY)

clean: 
	@echo "Deleting object files..."
	@rm -f $(OBJS) $(BONUS_OBJS) $(MLX_OBJS)
	@find $(MLX_DIRECTORY) -name "*.o" -type f -delete
	@echo "$(GREEN)Object files were deleted.$(WHITE)"

fclean: clean
	@rm -f $(NAME)
	@rm -f $(MINILIBX)
	@echo "$(GREEN)$(NAME) was deleted.$(WHITE)"

re: fclean all

.PHONY: all bonus clean fclean re