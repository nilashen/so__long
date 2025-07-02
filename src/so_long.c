
#include "so_long.h"

int main(int argc, char **argv)
{
    t_game_state controller;
    
    validate_args(argc, argv);
    init_game_state(&controller);
}