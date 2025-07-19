/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:38:10 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 12:34:43 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void load_textures(t_game_state *controller)
{
    controller->txt = malloc(sizeof(t_textures));
    controller->txt->walkway = mlx_load_png("items/walkway.png");
    controller->txt->wall = mlx_load_png("items/wall.png");
    controller->txt->character = mlx_load_png("items/character.png");
    controller->txt->item = mlx_load_png("items/item.png");
    controller->txt->door_locked = mlx_load_png("items/door_locked.png");
    controller->txt->door_unlocked = mlx_load_png("items/door_unlocked.png");
    if (!controller->txt->walkway || !controller->txt->wall || !controller->txt->character || 
        !controller->txt->item || !controller->txt->door_locked || !controller->txt->door_unlocked)
        ft_error_and_clean("Failed to load textures", controller);
}

void generate_sprite_images(t_game_state *controller)
{
    controller->img = malloc(sizeof(t_sprites));
    controller->img->walkway = mlx_texture_to_image(controller->display, controller->txt->walkway);
    controller->img->wall = mlx_texture_to_image(controller->display, controller->txt->wall);
    controller->img->character = mlx_texture_to_image(controller->display, controller->txt->character);
    controller->img->item = mlx_texture_to_image(controller->display, controller->txt->item);
    controller->img->door_locked = mlx_texture_to_image(controller->display, controller->txt->door_locked);
    controller->img->door_unlocked = mlx_texture_to_image(controller->display, controller->txt->door_unlocked);
    if (!controller->img->walkway || !controller->img->wall || !controller->img->character || 
        !controller->img->item || !controller->img->door_locked || !controller->img->door_unlocked)
        ft_error_and_clean("Failed to create images", controller);
}



static void render_tile(t_game_state *controller) 
{
    int i = 0;
    int j;
    
    while (i < controller->map.height) 
    {
        j = 0;
        while (j < controller->map.width) 
        {
            mlx_image_to_window(controller->display, controller->img->walkway, j * TILE_WIDTH, i * TILE_HEIGHT);
            if (controller->map.grid[i][j] == '1')
                mlx_image_to_window(controller->display, controller->img->wall, j * TILE_WIDTH, i * TILE_HEIGHT);
            else if (controller->map.grid[i][j] == 'E')
            {
                mlx_image_to_window(controller->display, controller->img->door_unlocked, j * TILE_WIDTH, i * TILE_HEIGHT);
                mlx_image_to_window(controller->display, controller->img->door_locked, j * TILE_WIDTH, i * TILE_HEIGHT);
            }
            else if (controller->map.grid[i][j] == 'C')
                mlx_image_to_window(controller->display, controller->img->item, j * TILE_WIDTH, i * TILE_HEIGHT);
            j++;
        }
        i++;
    }
}

static void render_player(t_game_state *controller) 
{
    int i = 0;
    int j;
    
    while (i < controller->map.height) 
    {
        j = 0;
        while (j < controller->map.width) 
        {
            if (controller->map.grid[i][j] == 'P')
                mlx_image_to_window(controller->display, controller->img->character, j * TILE_WIDTH, i * TILE_HEIGHT);
            j++;
        }
        i++;
    }
}

static void render_map(t_game_state *controller) 
{
    render_tile(controller);
    render_player(controller);
}

void setup_game_graphics(t_game_state *controller)
{
    int width = controller->map.width * TILE_WIDTH;
    int height = controller->map.height * TILE_HEIGHT;
	mlx_set_setting(MLX_STRETCH_IMAGE,true);
    controller->display = mlx_init(width, height, "so_long", true);
    if (!controller->display)
        ft_error_and_clean("Failed to initialize MLX", controller);
    load_textures(controller);
    generate_sprite_images(controller);
    render_map(controller);
}

