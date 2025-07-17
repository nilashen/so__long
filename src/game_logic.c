/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_logic.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 16:37:35 by nashena           #+#    #+#             */
/*   Updated: 2025/07/17 16:37:36 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void handle_keyboard_input(mlx_key_data_t keydata, void *param)
{
    t_game_state *controller = (t_game_state *)param;
    int next_col = controller->position.col;
    int next_row = controller->position.row;
    
    if (keydata.action != MLX_PRESS)
        return;
    if (keydata.key == MLX_KEY_ESCAPE)
    {
        clean_up(controller);
        exit(0);
    }
    get_new_position(keydata.key, &next_col, &next_row);
    if (check_valid_move(controller, next_col, next_row))
        execute_move(controller, next_col, next_row);
}

void get_new_position(int key, int *next_col, int *next_row)
{
    if (key == MLX_KEY_W || key == MLX_KEY_UP)
        (*next_row)--;
    else if (key == MLX_KEY_S || key == MLX_KEY_DOWN)
        (*next_row)++;
    else if (key == MLX_KEY_A || key == MLX_KEY_LEFT)
        (*next_col)--;
    else if (key == MLX_KEY_D || key == MLX_KEY_RIGHT)
        (*next_col)++;
}

int check_valid_move(t_game_state *controller, int col, int row)
{
    if (col < 0 || col >= controller->map.width || row < 0 || row >= controller->map.height)
        return (0);
    if (controller->map.grid[row][col] == '1')
        return (0);
    return (1);
}

void execute_move(t_game_state *controller, int next_col, int next_row)
{
    update_char_position(controller, next_col, next_row);
    controller->position.move_count++;
    ft_printf("Moves: %d\n", controller->position.move_count);
}
void update_char_position(t_game_state *controller, int next_col, int next_row)
{
    char target = controller->map.grid[next_row][next_col];
    
    controller->img->character->instances[0].x = next_col * TILE_WIDTH;
    controller->img->character->instances[0].y = next_row * TILE_HEIGHT;
    if (target == 'C')
        collect_item(controller, next_row, next_col);
    else if (target == 'E' && controller->count == controller->map.total_items)
        complete_level(controller);
    controller->position.col = next_col;
    controller->position.row = next_row;
}

void collect_item(t_game_state *controller, int row, int col)
{
    int i = 0;
    
    controller->map.grid[row][col] = '0';
    controller->count++;
    while (i < (int)controller->img->item->count)
    {
        if (controller->img->item->instances[i].x == col * TILE_WIDTH &&
            controller->img->item->instances[i].y == row * TILE_HEIGHT)
        {
            controller->img->item->instances[i].enabled = false;
            break;
        }
        i++;
    }

    if (controller->count == (int)controller->img->item->count)
    {
        mlx_delete_image(controller->display, controller->img->door_locked);        
    }
}

void complete_level(t_game_state *controller)
{
    ft_printf("Congratulations! You won in %d moves!\n", 
              controller->position.move_count + 1);
    clean_up(controller);
    exit(0);
}