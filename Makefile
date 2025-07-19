NAME         = so_long
LIBMLX       = ./MLX42
MLX_LIB      = $(LIBMLX)/build/libmlx42.a
CC           = cc -g

LIBS         = $(MLX_LIB) -ldl -L"$(HOME)/.brew/Cellar/glfw/3.3.8/lib" -lglfw -pthread -lm

LIBFT_DIR    = lib/libft
LIBFT        = $(LIBFT_DIR)/libft.a

PRINTF_DIR   = lib/ft_printf
PRINTF       = $(PRINTF_DIR)/libftprintf.a

CFLAGS       = -Wall -Wextra -Werror -fsanitize=address -Iinclude -I$(LIBFT_DIR) -I$(PRINTF_DIR) -I$(LIBMLX)/include
LDFLAGS      = $(LIBS) -L$(LIBFT_DIR) -lft -L$(PRINTF_DIR) -lftprintf

SRCS         = src/so_long.c \
               src/map_loader.c \
               src/path_finder.c \
               src/render.c \
               src/game_logic.c \
               src/initialize_utils.c \
               src/get_next_line.c \
               src/get_next_line_utils.c \
			   src/char_pos_utils.c \
			   src/map_validator.c \
			   src/error_handler.c \
			   src/clean_up_utils.c \

OBJS         = $(SRCS:.c=.o)

# ==================== RULES ====================

all: $(MLX_LIB) $(LIBFT) $(PRINTF) $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# ---------- MLX ----------
$(MLX_LIB):
	cd $(LIBMLX) && cmake -B build -S . && make -C build

mlx:
	git clone https://github.com/codam-coding-college/MLX42 $(LIBMLX); \
	cmake $(LIBMLX) -B $(LIBMLX)/build && cmake --build $(LIBMLX)/build -j4

# ---------- LIBFT ----------
$(LIBFT):
	$(MAKE) -s -C $(LIBFT_DIR)

# ---------- PRINTF ----------
$(PRINTF):
	$(MAKE) -s -C $(PRINTF_DIR)

# ---------- CLEAN ----------
clean:
	$(MAKE) -s -C $(LIBFT_DIR) clean
	$(MAKE) -s -C $(PRINTF_DIR) clean
	rm -rf $(OBJS)
	rm -rf $(LIBMLX)/build

fclean: clean
	$(MAKE) -s -C $(LIBFT_DIR) fclean
	$(MAKE) -s -C $(PRINTF_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re mlx
