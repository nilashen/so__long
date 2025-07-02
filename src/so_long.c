
#include "so_long.h"

void open_map_file(t_game_state *controller, char *filename)
{
    controller->fd = open(filename, O_RDONLY);
    if (controller->fd < 0)
        ft_error("Error opening map file");
}

int main(int argc, char **argv)
{
    t_game_state controller;
    
    validate_args(argc, argv);
    init_game_state(&controller);
    open_map_file(&controller, argv[1]);
    parse_map_file(&controller);
    close(controller.fd);
}