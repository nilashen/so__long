NAME = so_long

CC = cc
CFLAGS = -Wall -Wextra -Werror


SRC_DIR = src
SRCS = $(SRC_DIR)/so_long.c \
       $(SRC_DIR)/map_loader.c \
       $(SRC_DIR)/path_finder.c \
       $(SRC_DIR)/render.c \
       $(SRC_DIR)/game_logic.c \
       $(SRC_DIR)/utils.c \
	   $(SRC_DIR)/get_next_line.c \
	   $(SRC_DIR)/get_next_line_utils.c
OBJS = $(SRCS:.c=.o)

LIBFT_DIR = lib/libft
LIBFT = $(LIBFT_DIR)/libft.a


PRINTF_DIR = lib/ft_printf
PRINTF = $(PRINTF_DIR)/libftprintf.a
MLX_DIR = lib/MLX42
MLX = $(MLX_DIR)/build/libmlx42.a

LIBS := $(MLX) $(LIBFT) $(PRINTF) -ldl -lglfw -pthread -lm
HEADERS := -Iinclude -I$(MLX_DIR)/include -I$(LIBFT_DIR)/include



all: $(MLX) $(LIBFT) $(PRINTF) $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(LIBS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(HEADERS) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR)

$(PRINTF):
	make -C $(PRINTF_DIR)

$(MLX):
	cmake -B $(MLX_DIR)/build -S $(MLX_DIR)
	make -C $(MLX_DIR)/build

clean:
	rm -f $(OBJS)
	make clean -C $(LIBFT_DIR)

fclean: clean
	rm -f $(NAME)
	make fclean -C $(LIBFT_DIR)
	rm -rf $(MLX_DIR)/build

re: fclean all

.PHONY: all clean fclean re
