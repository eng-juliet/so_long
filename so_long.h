/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jhaddadi <jhaddadi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 13:59:10 by jhaddadi          #+#    #+#             */
/*   Updated: 2025/02/22 12:58:12 by jhaddadi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft/libft.h"
# include <X11/keysym.h>
# include <fcntl.h>
# include <mlx.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_copy
{
	char	**array;
	int		c;
	int		e;
	int		x;
	int		y;
}			t_copy;

typedef struct s_game
{
	void	*empty;
	void	*wall;
	void	*exit;
	void	*collectible;
	void	*player;
}			t_game;

typedef struct s_map
{
	char	*name;
	int		rows;
	int		columns;
	char	**array;
	int		c;
	int		y;
	int		x;
	void	*mlx;
	void	*wnd;
	int		moves;
	t_game	*game;
	t_copy	*copy;
}			t_map;

void		draw_backgroud(t_map *map);
void		draw_parts(t_map *map);
void		draw_player(t_map *map);
void		draw_map(t_map *map);
void		fill_map(int fd, t_map *map);
void		check_c_e(t_map *map);
void		check_player(t_map *map);
void		check_border(t_map *map);
void		check_errors(t_map *map);
void		error(char *str, t_map *map);
void		count_columns(t_map *map);
void		valid_path(t_map *map);
int			path_check(t_map *map, int x, int y);
void		copy_array(t_map *map);
void		images(t_map *map);
int			key_handler(int keycode, t_map *map);
void		handle_movement(t_map *map, int dx, int dy);
void		free_images(t_map *map);
int			ft_winner(t_map *map);
void		fix_map(t_map *map);
int			count_rows(int fd);
void		init_map(t_map *map);
void		init_game_copy(t_map *map);
int			check_format(char *map_name);
#endif
