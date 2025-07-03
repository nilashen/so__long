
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