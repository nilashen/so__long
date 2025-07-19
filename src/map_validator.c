/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validator.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 16:09:56 by nashena           #+#    #+#             */
/*   Updated: 2025/07/19 16:11:34 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	validate_map_structure(t_game_state *controller)
{
	if (controller->map.height < 3 || controller->map.width < 3)
		return (0);
	if (!verify_rect_shape(controller))
		return (0);
	if (!validate_walls_and_components(controller))
		return (0);
	return (controller->map.character_count == 1
		&& controller->map.exit_count == 1 && controller->map.total_items > 0);
}

int	verify_rect_shape(t_game_state *controller)
{
	int	i;

	i = 0;
	while (i < controller->map.height)
	{
		if ((int)ft_strlen(controller->map.grid[i]) != controller->map.width)
			return (0);
		i++;
	}
	return (1);
}

int	validate_walls_and_components(t_game_state *controller)
{
	int	i;
	int	j;

	i = 0;
	while (i < controller->map.height)
	{
		j = 0;
		while (j < controller->map.width)
		{
			if (!check_border_walls(controller, i, j))
				return (0);
			count_elements(controller, i, j);
			j++;
		}
		i++;
	}
	return (1);
}

int	check_border_walls(t_game_state *controller, int i, int j)
{
	if (i == 0 || i == controller->map.height - 1 || j == 0
		|| j == controller->map.width - 1)
	{
		if (controller->map.grid[i][j] != '1')
			return (0);
	}
	return (1);
}

void	count_elements(t_game_state *controller, int i, int j)
{
	char	c;

	c = controller->map.grid[i][j];
	if (c == 'P')
	{
		controller->map.character_count++;
		controller->position.col = j;
		controller->position.row = i;
	}
	else if (c == 'E')
		controller->map.exit_count++;
	else if (c == 'C')
		controller->map.total_items++;
	else if (c != '0' && c != '1')
		ft_error("Invalid character in map");
}
