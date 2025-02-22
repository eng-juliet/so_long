/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhaddadi <jhaddadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 13:55:48 by jhaddadi          #+#    #+#             */
/*   Updated: 2025/02/19 16:36:08 by jhaddadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	draw_background(t_map *map)
{
	int	row;
	int	col;
	int	a;

	row = 0;
	a = 35;
	while (map->array[row])
	{
		col = 0;
		while (map->array[row][col])
		{
			mlx_put_image_to_window(map->mlx, map->wnd, map->game->empty, col
				* a, row * a);
			col++;
		}
		row++;
	}
}

void	draw_parts(t_map *map)
{
	int	row;
	int	col;
	int	a;

	row = 0;
	a = 35;
	while (map->array[row])
	{
		col = 0;
		while (map->array[row][col])
		{
			if (map->array[row][col] == 'C')
				mlx_put_image_to_window(map->mlx, map->wnd,
					map->game->collectible, col * a, row * a);
			if (map->array[row][col] == 'E')
				mlx_put_image_to_window(map->mlx, map->wnd, map->game->exit, col
					* a, row * a);
			if (map->array[row][col] == '1')
				mlx_put_image_to_window(map->mlx, map->wnd, map->game->wall, col
					* a, row * a);
			col++;
		}
		row++;
	}
}

void	draw_player(t_map *map)
{
	int	a;

	a = 35;
	mlx_put_image_to_window(map->mlx, map->wnd, map->game->player, (map->y) * a,
		(map->x) * a);
}

void	draw_map(t_map *map)
{
	draw_background(map);
	draw_parts(map);
	draw_player(map);
}
