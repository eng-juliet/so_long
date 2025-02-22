/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhaddadi <jhaddadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 16:32:20 by jhaddadi          #+#    #+#             */
/*   Updated: 2025/02/22 13:01:48 by jhaddadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	fill_map(int fd, t_map *map)
{
	int	i;

	i = 0;
	while (i < map->rows)
	{
		map->array[i] = get_next_line(fd);
		if (!map->array[i])
			break ;
		i++;
	}
	free(get_next_line(fd));
	map->array[i] = NULL;
	if (i <= 3)
		error("invalid map", map);
	count_columns(map);
	fix_map(map);
	close(fd);
}

int	count_rows(int fd)
{
	int		i;
	char	*line;

	i = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		i++;
		free(line);
	}
	close(fd);
	return (i);
}

void	count_columns(t_map *map)
{
	int	rows;
	int	length;

	rows = 0;
	length = 0;
	if (!map->array || !map->array[0])
		error("invalid map", map);
	length = ft_strlen(map->array[0]);
	while (map->array[rows])
	{
		if ((int)ft_strlen(map->array[rows]) != length)
			error("The map is not rectangular", map);
		rows++;
	}
	map->columns = length;
}

void	fix_map(t_map *map)
{
	int	r;
	int	c;

	r = 0;
	c = 0;
	while (map->array[r])
	{
		c = 0;
		while (map->array[r][c])
		{
			if (map->array[r][c] == '\n')
				map->array[r][c] = '\0';
			c++;
		}
		r++;
	}
}
