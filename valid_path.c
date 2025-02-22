/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_path.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhaddadi <jhaddadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/12 12:52:46 by jhaddadi          #+#    #+#             */
/*   Updated: 2025/02/22 13:15:49 by jhaddadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	destroy_mlx(t_map *map)
{
	mlx_destroy_window(map->mlx, map->wnd);
	mlx_destroy_display(map->mlx);
	free(map->mlx);
}

void	error(char *str, t_map *map)
{
	int	i;

	i = 0;
	ft_putstr_fd(str, 1);
	if (map->array)
	{
		while (i < map->rows)
			free(map->array[i++]);
		free(map->array);
	}
	if (map->copy || map->copy->array)
	{
		i = 0;
		while (map->copy->array && i < map->rows)
			free(map->copy->array[i++]);
		free(map->copy->array);
		free(map->copy);
	}
	if (map->game)
		free_images(map);
	if (map->mlx && map->wnd)
		destroy_mlx(map);
	free(map);
	exit(1);
}

void	valid_path(t_map *map)
{
	copy_array(map);
	map->copy->c = map->c;
	map->copy->x = map->x;
	map->copy->y = map->y;
	map->copy->e = 1;
	if (!path_check(map, map->x, map->y))
		error("invalid path", map);
}

int	path_check(t_map *map, int x, int y)
{
	if (x < 0 || x >= map->rows || y < 0 || y >= map->columns)
		return (0);
	if (map->copy->c == 0 && map->copy->e == 0)
		return (1);
	if (map->copy->array[x][y] == '1')
		return (0);
	if (map->copy->array[x][y] == 'C')
		map->copy->c--;
	else if (map->copy->array[x][y] == 'E')
	{
		map->copy->e = 0;
		return (0);
	}
	map->copy->array[x][y] = '1';
	if (path_check(map, x, y - 1) || path_check(map, x + 1, y)
		|| path_check(map, x, y + 1) || path_check(map, x - 1, y))
		return (1);
	return (0);
}

void	copy_array(t_map *map)
{
	int	r;
	int	c;

	r = 0;
	map->copy->array = malloc(sizeof(char *) * (map->rows + 1));
	if (!map->copy->array)
		error("memory allocation failed", map);
	while (r < map->rows)
	{
		map->copy->array[r] = malloc(map->columns + 1);
		r++;
	}
	map->copy->array[map->rows] = NULL;
	r = 0;
	while (map->array[r])
	{
		c = 0;
		while (map->array[r][c])
		{
			map->copy->array[r][c] = map->array[r][c];
			c++;
		}
		map->copy->array[r++][c] = '\0';
	}
}
