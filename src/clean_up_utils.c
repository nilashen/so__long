/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:55:24 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 16:24:53 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	clean_up(t_game_state *controller)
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

void	free_map(t_game_state *controller)
{
	int	i;

	i = 0;
	while (controller->map.grid[i])
	{
		free(controller->map.grid[i]);
		i++;
	}
	free(controller->map.grid);
}

void	release_texture_memory(t_game_state *controller)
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

void	release_image_memory(t_game_state *controller)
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
