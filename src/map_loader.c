#include "so_long.h"

void count_map_dimensions(t_game_state *controller)
{
    controller->map.height = 0;
    while (controller->map.grid[controller->map.height])
        controller->map.height++;
    if (controller->map.height > 0)
        controller->map.width = ft_strlen(controller->map.grid[0]);
}

void parse_map_file(t_game_state *controller)
{
    char *line;
    char *temp;
    char *map_str = ft_strdup("");
    
    while ((line = get_next_line(controller->fd)) != NULL)
    {
        temp = map_str;
        map_str = ft_strjoin(map_str, line);
        free(temp);
        free(line);
    }
    controller->map.grid = ft_split(map_str, '\n');
    free(map_str);
    if (!controller->map.grid)
        ft_error("Failed to parse map");
    count_map_dimensions(controller);
}