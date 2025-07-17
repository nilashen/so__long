/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_finder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:38:05 by nashena           #+#    #+#             */
/*   Updated: 2025/07/17 16:38:06 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int validate_path_solvable(t_game_state *controller)
{
    char **temp_map;
    int collectibles_found = 0;
    int exit_found = 0;
    
    temp_map = create_temp_map(controller);
    flood_fill(temp_map, controller->position.col, controller->position.row, 
               controller->map.height, controller->map.width);
    count_reachable_items(controller, temp_map, &collectibles_found, &exit_found);
    free_temp_map(temp_map, controller->map.height);
    return (collectibles_found == controller->map.total_items && exit_found);
}
char **create_temp_map(t_game_state *controller)
{
    char **temp_map;
    int i = 0;
    
    temp_map = malloc(sizeof(char *) * (controller->map.height + 1));
    while (i < controller->map.height)
    {
        temp_map[i] = ft_strdup(controller->map.grid[i]);
        i++;
    }
    temp_map[i] = NULL;
    return (temp_map);
}
void flood_fill(char **map, int col, int row, int rows, int cols)
{
    if (col < 0 || col >= cols || row < 0 || row >= rows)
        return;
    if (map[row][col] == '1' || map[row][col] == 'F')
        return;
    map[row][col] = 'F';
    flood_fill(map, col + 1, row, rows, cols);
    flood_fill(map, col - 1, row, rows, cols);
    flood_fill(map, col, row + 1, rows, cols);
    flood_fill(map, col, row - 1, rows, cols);
}
void count_reachable_items(t_game_state *controller, char **temp_map, 
                          int *items_found, int *exit_found)
{
    int i = 0;
    int j;
    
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

void free_temp_map(char **temp_map, int rows)
{
    int i = 0;
    
    while (i < rows)
    {
        free(temp_map[i]);
        i++;
    }
    free(temp_map);
}
