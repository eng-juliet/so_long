/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhaddadi <jhaddadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 13:54:18 by jhaddadi          #+#    #+#             */
/*   Updated: 2025/02/22 11:35:11 by jhaddadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	images(t_map *map)
{
	int	w;
	int	h;

	map->game->empty = mlx_xpm_file_to_image(map->mlx,
			"textures/empty.xpm", &w, &h);
	if (!map->game->empty)
		error("failed to load image", map);
	map->game->wall = mlx_xpm_file_to_image(map->mlx,
			"textures/wall.xpm", &w, &h);
	if (!map->game->wall)
		error("failed to load image", map);
	map->game->exit = mlx_xpm_file_to_image(map->mlx,
			"textures/exit.xpm", &w, &h);
	if (!map->game->exit)
		error("failed to load image", map);
	map->game->collectible = mlx_xpm_file_to_image(map->mlx,
			"textures/collectible.xpm", &w, &h);
	if (!map->game->collectible)
		error("failed to load image", map);
	map->game->player = mlx_xpm_file_to_image(map->mlx,
			"textures/player.xpm", &w, &h);
	if (!map->game->player)
		error("failed to load image", map);
}

int	ft_winner(t_map *map)
{
	int	i;

	i = 0;
	if (map->array)
	{
		while (i < map->rows)
			free(map->array[i++]);
		free(map->array);
	}
	free_images(map);
	if (map->copy && map->copy->array)
	{
		i = 0;
		while (i < map->rows)
			free(map->copy->array[i++]);
		free(map->copy->array);
		free(map->copy);
	}
	mlx_destroy_window(map->mlx, map->wnd);
	mlx_destroy_display(map->mlx);
	free(map->mlx);
	free(map);
	exit(0);
	return (0);
}

void	free_images(t_map *map)
{
	if (map->game)
	{
		if (map->game->empty)
			mlx_destroy_image(map->mlx, map->game->empty);
		if (map->game->wall)
			mlx_destroy_image(map->mlx, map->game->wall);
		if (map->game->exit)
			mlx_destroy_image(map->mlx, map->game->exit);
		if (map->game->collectible)
			mlx_destroy_image(map->mlx, map->game->collectible);
		if (map->game->player)
			mlx_destroy_image(map->mlx, map->game->player);
		free(map->game);
	}
}

int	key_handler(int keycode, t_map *map)
{
	if (keycode == XK_Escape)
		ft_winner(map);
	else if (keycode == XK_w || keycode == XK_Up)
		handle_movement(map, -1, 0);
	else if (keycode == XK_s || keycode == XK_Down)
		handle_movement(map, 1, 0);
	else if (keycode == XK_d || keycode == XK_Right)
		handle_movement(map, 0, 1);
	else if (keycode == XK_a || keycode == XK_Left)
		handle_movement(map, 0, -1);
	return (0);
}

void	handle_movement(t_map *map, int dx, int dy)
{
	int		new_x;
	int		new_y;
	char	next;

	new_x = map->x + dx;
	new_y = map->y + dy;
	if (new_x < 0 || new_x >= map->rows || new_y < 0 || new_y >= map->columns)
		return ;
	next = map->array[new_x][new_y];
	if (next == '1' || (next == 'E' && map->c != 0))
		return ;
	if (next == 'C')
		map->c--;
	map->array[map->x][map->y] = '0';
	map->array[new_x][new_y] = 'P';
	map->x = new_x;
	map->y = new_y;
	draw_map(map);
	map->moves++;
	ft_putstr_fd("Moves:", 1);
	ft_putnbr_fd(map->moves, 1);
	ft_putstr_fd("\n", 1);
	if (next == 'E' && map->c == 0)
		ft_winner(map);
}
