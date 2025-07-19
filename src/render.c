/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:38:10 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 16:30:23 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	draw_tile_detail(t_game_state *controller, int i, int j)
{
	if (controller->map.grid[i][j] == '1')
		mlx_image_to_window(controller->display, controller->img->wall, j
			* TILE_WIDTH, i * TILE_HEIGHT);
	else if (controller->map.grid[i][j] == 'E')
	{
		mlx_image_to_window(controller->display, controller->img->door_unlocked,
			j * TILE_WIDTH, i * TILE_HEIGHT);
		mlx_image_to_window(controller->display, controller->img->door_locked, j
			* TILE_WIDTH, i * TILE_HEIGHT);
	}
	else if (controller->map.grid[i][j] == 'C')
		mlx_image_to_window(controller->display, controller->img->item, j
			* TILE_WIDTH, i * TILE_HEIGHT);
}

static void	render_tile(t_game_state *controller)
{
	int	i;
	int	j;

	i = 0;
	while (i < controller->map.height)
	{
		j = 0;
		while (j < controller->map.width)
		{
			mlx_image_to_window(controller->display, controller->img->walkway, j
				* TILE_WIDTH, i * TILE_HEIGHT);
			draw_tile_detail(controller, i, j);
			j++;
		}
		i++;
	}
}

static void	render_player(t_game_state *controller)
{
	int	i;
	int	j;

	i = 0;
	while (i < controller->map.height)
	{
		j = 0;
		while (j < controller->map.width)
		{
			if (controller->map.grid[i][j] == 'P')
				mlx_image_to_window(controller->display,
					controller->img->character, j * TILE_WIDTH, i
					* TILE_HEIGHT);
			j++;
		}
		i++;
	}
}

static void	render_map(t_game_state *controller)
{
	render_tile(controller);
	render_player(controller);
}

void	setup_game_graphics(t_game_state *controller)
{
	int	width;
	int	height;

	width = controller->map.width * TILE_WIDTH;
	height = controller->map.height * TILE_HEIGHT;
	mlx_set_setting(MLX_STRETCH_IMAGE, true);
	controller->display = mlx_init(width, height, "so_long", true);
	if (!controller->display)
		ft_error_and_clean("Failed to initialize MLX", controller);
	load_textures(controller);
	generate_sprite_images(controller);
	render_map(controller);
}
