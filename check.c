/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhaddadi <jhaddadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 13:55:17 by jhaddadi          #+#    #+#             */
/*   Updated: 2025/02/22 12:59:06 by jhaddadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	check_c_e(t_map *map)
{
	int	row;
	int	col;
	int	e;
	int	c;

	row = 0;
	e = 0;
	c = 0;
	while (map->array[row])
	{
		col = 0;
		while (map->array[row][col])
		{
			if (map->array[row][col] == 'E')
				e++;
			if (map->array[row][col] == 'C')
				c++;
			col++;
		}
		row++;
	}
	if (e != 1 || c < 1)
		error("invalid map", map);
	map->c = c;
}

void	check_char(t_map *map, int row, int col)
{
	if (!(map->array[row][col] == 'P' || map->array[row][col] == 'C'
		|| map->array[row][col] == 'E' || map->array[row][col] == '0'
		|| map->array[row][col] == '1'))
		error("Invalid charecter\n", map);
}

void	check_player(t_map *map)
{
	int	row;
	int	col;
	int	p;

	row = 0;
	p = 0;
	while (map->array[row])
	{
		col = 0;
		while (map->array[row][col])
		{
			check_char(map, row, col);
			if (map->array[row][col] == 'P')
			{
				p++;
				map->x = row;
				map->y = col;
			}
			col++;
		}
		row++;
	}
	if (p != 1)
		error("invalid map", map);
}

void	check_border(t_map *map)
{
	int	r;
	int	c;

	r = 0;
	while (map->array[r])
	{
		c = 0;
		while (map->array[r][c])
		{
			if (r == 0 || r == map->rows - 1)
			{
				if (map->array[r][c] != '1')
					error("map is not enclosed by 1s", map);
			}
			if (c == 0 || c == map->columns - 1)
			{
				if (map->array[r][c] != '1')
					error("map is not enclosed by 1s", map);
			}
			c++;
		}
		r++;
	}
}

void	check_errors(t_map *map)
{
	check_c_e(map);
	check_player(map);
	check_border(map);
	valid_path(map);
}
