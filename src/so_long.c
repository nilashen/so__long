/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:38:14 by nashena           #+#    #+#             */
/*   Updated: 2025/07/17 16:38:15 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "so_long.h"

void open_map_file(t_game_state *controller, char *filename)
{
    controller->fd = open(filename, O_RDONLY);
    if (controller->fd < 0)
        ft_error("Error opening map file");
}
void validate_map(t_game_state *controller)
{
    if (!validate_map_structure(controller))
        ft_error_and_clean("Invalid map", controller);
    if (!validate_path_solvable(controller))
        ft_error_and_clean("No valid path", controller);
}

int main(int argc, char **argv)
{
    t_game_state controller;
    
    validate_args(argc, argv);
    init_game_state(&controller);
    open_map_file(&controller, argv[1]);
    parse_map_file(&controller);
    close(controller.fd);
    validate_map(&controller);
    setup_game_graphics(&controller);
    mlx_key_hook(controller.display, handle_keyboard_input, &controller);
	mlx_loop(controller.display);
	clean_up(&controller);
	return (0);
}