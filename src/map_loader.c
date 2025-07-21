/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_loader.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:38:01 by nashena           #+#    #+#             */
/*   Updated: 2025/07/21 18:16:15 by nashena          ###   ########.fr       */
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

// void	parse_map_file(t_game_state *controller)
// {
// 	char	*line;
// 	char	*temp;
// 	char	*map_str;

// 	map_str = ft_strdup("");
// 	line = get_next_line(controller->fd);
// 	while (line != NULL)
// 	{
// 		temp = map_str;
// 		map_str = ft_strjoin(map_str, line);
// 		free(temp);
// 		free(line);
// 		line = get_next_line(controller->fd);
// 	}
// 	controller->map.grid = ft_split(map_str, '\n');
// 	free(map_str);
// 	if (!controller->map.grid)
// 		ft_error("Failed to parse map");
// 	count_map_dimensions(controller);
// }

static int	ft_strcmp(char *s1, char *s2)
{
	while (*s1 && *s2 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return (*s1 - *s2);
}

static void	validate_and_append_line(char **map_str, char *line,
		bool *first_line, bool *empty_line_found)
{
	char	*temp;

	if (ft_strcmp(line, "\n") == 0)
		*empty_line_found = true;
	if (*first_line && (line[0] == '\n' || line[0] == '\0'))
	{
		free(line);
		free(*map_str);
		ft_error("Map starts with empty line");
	}
	*first_line = false;
	temp = *map_str;
	*map_str = ft_strjoin(*map_str, line);
	free(temp);
	free(line);
}

static char	*read_map_lines(int fd)
{
	char	*line;
	char	*map_str;
	bool	empty_line_found;
	bool	first_line;

	map_str = ft_strdup("");
	empty_line_found = false;
	first_line = true;
	if (!map_str)
		ft_error("Memory allocation failed");
	line = get_next_line(fd);
	if (!line)
		ft_error("Map file is empty");
	while (line)
	{
		validate_and_append_line(&map_str, line, &first_line,
			&empty_line_found);
		line = get_next_line(fd);
	}
	if (map_str[0] && map_str[ft_strlen(map_str) - 1] == '\n')
		ft_error("Map ends with empty line");
	if (empty_line_found)
		ft_error("Map contains empty lines");
	return (map_str);
}

void	parse_map_file(t_game_state *controller)
{
	char	*map_str;

	map_str = read_map_lines(controller->fd);
	controller->map.grid = ft_split(map_str, '\n');
	free(map_str);
	if (!controller->map.grid)
		ft_error("Failed to parse map");
	count_map_dimensions(controller);
}
