
#ifndef SO_LONG_H
# define SO_LONG_H

/* PROJECT INCLUDES */
# include "../lib/MLX42/include/MLX42/MLX42.h"
# include "../lib/Libft/libft.h"

/* DATA STRUCTURES */
typedef struct s_game_state
{
    mlx_t				*display;
	t_map_data			map;
	t_player_position	position;
	struct s_textures	*txt;
	struct s_sprites	*img;
    int					count;
	int					finish_game;

}	t_game_state;

typedef struct s_player_position
{
	int					col;
	int					row;
	unsigned int		move_count;
}	t_player_position;

typedef struct s_map_data
{
    char	**grid;
	int		width;
	int		height;
    int		total_items;
	int		character_count;
	int		exit_count;
}	t_map_data;

/* FUNCTION PROTOTYPES */

void	validate_args(int argc, char **argv);
void    ft_error(char *msg);
void    init_game_state(t_game_state *controller);
#endif