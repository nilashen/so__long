/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_finder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:38:05 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 15:14:28 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	validate_path_solvable(t_game_state *controller)
{
	t_map_data	temp_map_data;
	char		**temp_map;
	int			collectibles_found;
	int			exit_found;

	collectibles_found = 0;
	exit_found = 0;
	temp_map = create_temp_map(controller);
	temp_map_data = controller->map;
	temp_map_data.grid = temp_map;
	flood_fill(&temp_map_data, controller->position.col,
		controller->position.row);
	count_reachable_items(controller, temp_map, &collectibles_found,
		&exit_found);
	free_temp_map(temp_map, controller->map.height);
	return (collectibles_found == controller->map.total_items && exit_found);
}

char	**create_temp_map(t_game_state *controller)
{
	char	**temp_map;
	int		i;

	i = 0;
	temp_map = malloc(sizeof(char *) * (controller->map.height + 1));
	while (i < controller->map.height)
	{
		temp_map[i] = ft_strdup(controller->map.grid[i]);
		i++;
	}
	temp_map[i] = NULL;
	return (temp_map);
}

void	flood_fill(t_map_data *map_data, int col, int row)
{
	if (col < 0 || col >= map_data->width || row < 0 || row >= map_data->height)
		return ;
	if (map_data->grid[row][col] == '1' || map_data->grid[row][col] == 'F')
		return ;
	map_data->grid[row][col] = 'F';
	flood_fill(map_data, col + 1, row);
	flood_fill(map_data, col - 1, row);
	flood_fill(map_data, col, row + 1);
	flood_fill(map_data, col, row - 1);
}

void	count_reachable_items(t_game_state *controller, char **temp_map,
		int *items_found, int *exit_found)
{
	int	i;
	int	j;

	i = 0;
	while (i < controller->map.height)
	{
		j = 0;
		while (j < controller->map.width)
		{
			if (temp_map[i][j] == 'F')
			{
				if (controller->map.grid[i][j] == 'C')
					(*items_found)++;
				else if (controller->map.grid[i][j] == 'E')
					*exit_found = 1;
			}
			j++;
		}
		i++;
	}
}

void	free_temp_map(char **temp_map, int rows)
{
	int	i;

	i = 0;
	while (i < rows)
	{
		free(temp_map[i]);
		i++;
	}
	free(temp_map);
}
