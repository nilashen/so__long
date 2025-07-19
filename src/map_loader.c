/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_loader.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:38:01 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 16:12:11 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	count_map_dimensions(t_game_state *controller)
{
	controller->map.height = 0;
	while (controller->map.grid[controller->map.height])
		controller->map.height++;
	if (controller->map.height > 0)
		controller->map.width = ft_strlen(controller->map.grid[0]);
}

void	parse_map_file(t_game_state *controller)
{
	char	*line;
	char	*temp;
	char	*map_str;

	map_str = ft_strdup("");
	line = get_next_line(controller->fd);
	while (line != NULL)
	{
		temp = map_str;
		map_str = ft_strjoin(map_str, line);
		free(temp);
		free(line);
		line = get_next_line(controller->fd);
	}
	controller->map.grid = ft_split(map_str, '\n');
	free(map_str);
	if (!controller->map.grid)
		ft_error("Failed to parse map");
	count_map_dimensions(controller);
}
