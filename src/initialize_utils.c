/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialize_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 16:23:47 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 16:31:10 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	validate_args(int argc, char **argv)
{
	int	len;

	if (argc != 2)
		ft_error("Usage: ./so_long <map.ber>");
	len = ft_strlen(argv[1]);
	if (len < 4 || ft_strncmp(argv[1] + len - 4, ".ber", 4) != 0)
		ft_error("Map file must have .ber extension");
}

void	init_game_state(t_game_state *controller)
{
	controller->display = NULL;
	controller->txt = NULL;
	controller->img = NULL;
	controller->map.grid = NULL;
	controller->map.height = 0;
	controller->map.width = 0;
	controller->map.total_items = 0;
	controller->map.character_count = 0;
	controller->map.exit_count = 0;
	controller->position.col = 0;
	controller->position.row = 0;
	controller->position.move_count = 0;
	controller->count = 0;
	controller->finish_game = 0;
}

void	load_textures(t_game_state *controller)
{
	controller->txt = malloc(sizeof(t_textures));
	controller->txt->walkway = mlx_load_png("items/walkway.png");
	controller->txt->wall = mlx_load_png("items/wall.png");
	controller->txt->character = mlx_load_png("items/character.png");
	controller->txt->item = mlx_load_png("items/item.png");
	controller->txt->door_locked = mlx_load_png("items/door_locked.png");
	controller->txt->door_unlocked = mlx_load_png("items/door_unlocked.png");
	if (!controller->txt->walkway || !controller->txt->wall
		|| !controller->txt->character || !controller->txt->item
		|| !controller->txt->door_locked || !controller->txt->door_unlocked)
		ft_error_and_clean("Failed to load textures", controller);
}

void	generate_sprite_images(t_game_state *controller)
{
	controller->img = malloc(sizeof(t_sprites));
	controller->img->walkway = mlx_texture_to_image(controller->display,
			controller->txt->walkway);
	controller->img->wall = mlx_texture_to_image(controller->display,
			controller->txt->wall);
	controller->img->character = mlx_texture_to_image(controller->display,
			controller->txt->character);
	controller->img->item = mlx_texture_to_image(controller->display,
			controller->txt->item);
	controller->img->door_locked = mlx_texture_to_image(controller->display,
			controller->txt->door_locked);
	controller->img->door_unlocked = mlx_texture_to_image(controller->display,
			controller->txt->door_unlocked);
	if (!controller->img->walkway || !controller->img->wall
		|| !controller->img->character || !controller->img->item
		|| !controller->img->door_locked || !controller->img->door_unlocked)
		ft_error_and_clean("Failed to create images", controller);
}
