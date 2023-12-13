# Don't forget to add the 
CC = gcc
FLAGS = -Wall -Wextra -Werror -O3 # -fsanitize=address
NAME = fdf
BONUS = 
LIBFT_SRCS = $(wildcard src/libft/*.c) # WARNING remove/change wildcard before submission
INCLUDES = -I/includes -Imlx_home
MLX = mlx_home
OBJS = $(SRC:.c=.o)
MLX_OBJS = $(SRC:.c=.o)
BONUS_OBJS = $(BONUS:.c=.o)
SRC = main.c $(LIBFT_SRCS) src/ft_arr_len.c

all: $(NAME)

.c.o:
	@$(CC) $(FLAGS) -c $< -o $(<:.c=.o) $(INCLUDES)

$(NAME): $(OBJS)
	@$(CC) $(FLAGS) $(OBJS) -lm -Lmlx_school -lmlx -framework OpenGL -framework AppKit -o $(NAME)
	@echo compilation success

bonus: $(OBJS) $(BONUS_OBJS)
	$(CC) $(FLAGS) $(OBJS) $(BONUS_OBJS) -lm -o $(NAME)

clean: 
	rm -f $(OBJS) $(BONUS_OBJS) $(MLX_OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re