/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_pos_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 15:41:20 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 15:43:01 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	update_char_position(t_game_state *controller, int next_col,
		int next_row)
{
	char	target;

	target = controller->map.grid[next_row][next_col];
	controller->img->character->instances[0].x = next_col * TILE_WIDTH;
	controller->img->character->instances[0].y = next_row * TILE_HEIGHT;
	if (target == 'C')
		collect_item(controller, next_row, next_col);
	else if (target == 'E' && controller->count == controller->map.total_items)
		complete_level(controller);
	controller->position.col = next_col;
	controller->position.row = next_row;
}

void	collect_item(t_game_state *controller, int row, int col)
{
	int	i;

	i = 0;
	controller->map.grid[row][col] = '0';
	controller->count++;
	while (i < (int)controller->img->item->count)
	{
		if (controller->img->item->instances[i].x == col * TILE_WIDTH
			&& controller->img->item->instances[i].y == row * TILE_HEIGHT)
		{
			controller->img->item->instances[i].enabled = false;
			break ;
		}
		i++;
	}
	if (controller->count == (int)controller->img->item->count)
	{
		mlx_delete_image(controller->display, controller->img->door_locked);
	}
}

void	complete_level(t_game_state *controller)
{
	ft_printf("Congratulations! You won in %d moves!\n",
		controller->position.move_count + 1);
	clean_up(controller);
	exit(0);
}
