/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:55:24 by nashena           #+#    #+#             */
/*   Updated: 2025/07/17 16:55:25 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "so_long.h"

void validate_args(int argc, char **argv)
{
    int len;
    
    if (argc != 2)
        ft_error("Usage: ./so_long <map.ber>");
    len = ft_strlen(argv[1]);
    if (len < 4 || ft_strncmp(argv[1] + len - 4, ".ber", 4) != 0)
        ft_error("Map file must have .ber extension");
}
void ft_error(char *msg)
{
    ft_printf("Error\n%s\n", msg);
    exit(1);
}

void init_game_state(t_game_state *controller)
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
void ft_error_and_clean(char *msg, t_game_state *controller)
{
    ft_printf("Error\n%s\n", msg);
    clean_up(controller);
    exit(1);
}
void clean_up(t_game_state *controller)
{
    if (controller->map.grid)
        free_map(controller);
    
    if (controller->txt)
    {
        release_texture_memory(controller);
        free(controller->txt);
    }
    
    if (controller->img)
    {
        release_image_memory(controller);
        free(controller->img);
    }
    
    if (controller->display)
        mlx_terminate(controller->display);
}

void free_map(t_game_state *controller)
{
    int i = 0;
    
    while (controller->map.grid[i])
    {
        free(controller->map.grid[i]);
        i++;
    }
    free(controller->map.grid);
}

void release_texture_memory(t_game_state *controller)
{
    if (controller->txt->walkway)
        mlx_delete_texture(controller->txt->walkway);
    if (controller->txt->wall)
        mlx_delete_texture(controller->txt->wall);
    if (controller->txt->character)
        mlx_delete_texture(controller->txt->character);
    if (controller->txt->item)
        mlx_delete_texture(controller->txt->item);
    if (controller->txt->door_locked)
        mlx_delete_texture(controller->txt->door_locked);
    if (controller->txt->door_unlocked)
        mlx_delete_texture(controller->txt->door_unlocked);
}

void release_image_memory(t_game_state *controller)
{
    if (controller->img->walkway)
        mlx_delete_image(controller->display, controller->img->walkway);
    if (controller->img->wall)
        mlx_delete_image(controller->display, controller->img->wall);
    if (controller->img->character)
        mlx_delete_image(controller->display, controller->img->character);
    if (controller->img->item)
        mlx_delete_image(controller->display, controller->img->item);
    if (controller->img->door_locked)
        mlx_delete_image(controller->display, controller->img->door_locked);
    if (controller->img->door_unlocked)
        mlx_delete_image(controller->display, controller->img->door_unlocked);
}