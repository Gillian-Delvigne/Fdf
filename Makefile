CC = gcc
FLAGS = -Wall -Wextra -Werror -g -g3 # -fsanitize=address
MLX_DIRECTORY = mlx
NAME = fdf
BONUS = 
LIBRARIES = -lm -L$(MLX_DIRECTORY) -lmlx -framework OpenGL -framework AppKit
INCLUDES = -I/includes -I$(MLX_DIRECTORY)
MINILIBX = $(MLX_DIRECTORY)/libmlx.a

# Source files
LIBFT_SRCS = ft_isalpha.c ft_isdigit.c ft_isalnum.c ft_isascii.c ft_isprint.c ft_strlen.c ft_memset.c ft_bzero.c \
ft_memcpy.c ft_memmove.c ft_strlcpy.c ft_strlcat.c ft_toupper.c ft_tolower.c ft_strchr.c ft_strrchr.c \
ft_strncmp.c ft_memchr.c ft_memcmp.c ft_strnstr.c ft_atoi.c ft_calloc.c ft_strdup.c ft_substr.c \
ft_strjoin.c ft_strtrim.c ft_split.c ft_itoa.c ft_strmapi.c ft_striteri.c ft_putchar_fd.c ft_putstr_fd.c \
ft_putendl_fd.c ft_putnbr_fd.c ft_lstnew_bonus.c ft_lstadd_front_bonus.c ft_lstsize_bonus.c \
ft_lstlast_bonus.c ft_lstadd_back_bonus.c ft_lstdelone_bonus.c ft_lstclear_bonus.c ft_lstiter_bonus.c ft_lstmap_bonus.c \
ft_printf.c ft_putchar.c ft_putstr.c ft_putnbr.c ft_putuint.c ft_putnbrbase.c ft_putaddress.c ft_putulong.c \
ft_printchar.c ft_printstr.c ft_printnbr.c ft_printuint.c ft_printaddress.c ft_printhex.c get_next_line.c get_next_line_utils.c

SRC = $(addprefix src/, $(addprefix libft/,$(LIBFT_SRCS)) main.c fdf_init.c map_init.c parse_file.c error.c utils.c utils2.c \
create_img.c handle_events.c color.c geometry.c geometry2.c draw.c)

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