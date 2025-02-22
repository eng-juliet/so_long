/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhaddadi <jhaddadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 13:54:52 by jhaddadi          #+#    #+#             */
/*   Updated: 2025/02/22 12:18:29 by jhaddadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	init_map(t_map *map)
{
	map->rows = 0;
	map->columns = 0;
	map->array = NULL;
	map->c = 0;
	map->y = 0;
	map->x = 0;
	map->mlx = NULL;
	map->wnd = NULL;
	map->moves = 0;
	init_game_copy(map);
}

void	init_game_copy(t_map *map)
{
	map->game = malloc(sizeof(t_game));
	if (!map->game)
		error("memory allocation failed", map);
	map->game->empty = NULL;
	map->game->wall = NULL;
	map->game->exit = NULL;
	map->game->collectible = NULL;
	map->game->player = NULL;
	map->copy = malloc(sizeof(t_copy));
	if (!map->copy)
		error("memory allocation failed", map);
	map->copy->array = NULL;
	map->copy->c = 0;
	map->copy->e = 1;
	map->copy->x = 0;
	map->copy->y = 0;
}

int	check_format(char *map_name)
{
	int	len;

	len = ft_strlen(map_name);
	if (map_name[len - 1] == 'r' && map_name[len - 2] == 'e'
		&& map_name[len - 3] == 'b' && map_name[len - 4] == '.')
		return (1);
	return (0);
}

void	start_game(t_map *map)
{
	check_errors(map);
	map->mlx = mlx_init();
	if (!map->mlx)
		error("mlx failed", map);
	map->wnd = mlx_new_window(map->mlx, map->columns * 35, map->rows * 35,
			"So_Long");
	images(map);
	draw_map(map);
	mlx_hook(map->wnd, 2, 1L << 0, key_handler, map);
	mlx_hook(map->wnd, 17, 0, ft_winner, map);
	mlx_loop(map->mlx);
}

int	main(int argc, char *argv[])
{
	t_map	*map;
	int		fd;

	if (argc != 2 || !check_format(argv[1]))
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		exit (1);
	map = malloc(sizeof(t_map));
	if (!map)
		return (1);
	map->name = argv[1];
	init_map(map);
	map->rows = count_rows(fd);
	fd = open(map->name, O_RDONLY);
	if (fd < 0)
		error("error", map);
	map->array = malloc(sizeof(char *) * (map->rows + 1));
	if (!map->array)
		exit(1);
	fill_map(fd, map);
	start_game(map);
	return (0);
}
