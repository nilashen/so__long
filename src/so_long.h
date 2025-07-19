/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:55:15 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 15:10:34 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

/* PROJECT INCLUDES */
# include "../MLX42/include/MLX42/MLX42.h"
# include "../lib/ft_printf/ft_printf.h"
# include "../lib/libft/libft.h"

/* STANDARD LIBRARIES */
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

/* CONFIGURATION CONSTANTS */
# define TILE_WIDTH 32
# define TILE_HEIGHT 32
# define MAX_MAP_WIDTH 2500
# define MAX_MAP_HEIGHT 2500

/* DATA STRUCTURES */
typedef struct s_map_data
{
	char				**grid;
	int					width;
	int					height;
	int					total_items;
	int					character_count;
	int					exit_count;
}						t_map_data;

typedef struct s_player_position
{
	int					col;
	int					row;
	unsigned int		move_count;
}						t_player_position;

typedef struct s_game_state
{
	mlx_t				*display;
	t_map_data			map;
	t_player_position	position;
	struct s_textures	*txt;
	struct s_sprites	*img;
	int					count;
	int					finish_game;
	int					fd;
}						t_game_state;

typedef struct s_textures
{
	mlx_texture_t		*wall;
	mlx_texture_t		*walkway;
	mlx_texture_t		*character;
	mlx_texture_t		*item;
	mlx_texture_t		*door_locked;
	mlx_texture_t		*door_unlocked;
}						t_textures;

typedef struct s_sprites
{
	mlx_image_t			*wall;
	mlx_image_t			*walkway;
	mlx_image_t			*character;
	mlx_image_t			*item;
	mlx_image_t			*door_locked;
	mlx_image_t			*door_unlocked;
}						t_sprites;

/* FUNCTION PROTOTYPES */

void					validate_args(int argc, char **argv);
void					ft_error(char *msg);
void					init_game_state(t_game_state *controller);
void					open_map_file(t_game_state *controller, char *filename);
void					parse_map_file(t_game_state *controller);
void					count_map_dimensions(t_game_state *controller);
void					validate_map(t_game_state *controller);
int						validate_map_structure(t_game_state *controller);
int						verify_rect_shape(t_game_state *controller);
int						validate_walls_and_components(t_game_state *controller);
int						check_border_walls(t_game_state *controller, int i,
							int j);
void					count_elements(t_game_state *controller, int i, int j);
void					ft_error_and_clean(char *msg, t_game_state *controller);
int						validate_path_solvable(t_game_state *controller);
char					**create_temp_map(t_game_state *controller);
void					flood_fill(t_map_data *map_data, int col, int row);
void					count_reachable_items(t_game_state *controller,
							char **temp_map, int *items_found, int *exit_found);
void					setup_game_graphics(t_game_state *controller);
void					load_textures(t_game_state *controller);
void					generate_sprite_images(t_game_state *controller);
void					handle_keyboard_input(mlx_key_data_t keydata,
							void *param);
void					clean_up(t_game_state *controller);
void					free_map(t_game_state *controller);
void					release_texture_memory(t_game_state *controller);
void					release_image_memory(t_game_state *controller);
void					get_new_position(int key, int *next_col, int *next_row);
int						check_valid_move(t_game_state *controller, int col,
							int row);
void					execute_move(t_game_state *controller, int next_col,
							int next_row);
void					update_char_position(t_game_state *controller,
							int next_col, int next_row);
void					collect_item(t_game_state *controller, int row,
							int col);
void					complete_level(t_game_state *controller);
void					free_temp_map(char **temp_map, int rows);
char					*get_next_line(int fd);
size_t					ft_strlen(const char *s);
char					*ft_strchr(const char *s, int c);
void					*ft_memcpy(void *dst, const void *src, size_t n);
char					*ft_strjoin(char const *temp_storage,
							char const *buffer);

#endif