/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   playable_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:36:59 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/22 15:22:52 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	**copy_map(char **map, int height)
{
	char	**new_map;
	int		i;

	new_map = malloc(sizeof(char *) * (height + 1));
	if (!new_map)
		return (NULL);
	i = 0;
	while (i < height)
	{
		new_map[i] = ft_strdup(map[i]);
		if (!new_map[i])
		{
			free_map_pm(new_map);
			return (NULL);
		}
		i++;
	}
	new_map[height] = NULL;
	return (new_map);
}

static int	find_player(t_game *so_long)
{
	int	x;
	int	y;

	y = 0;
	while (y < so_long->height)
	{
		x = 0;
		while (x < so_long->width)
		{
			if (so_long->map[y][x] == 'P')
			{
				so_long->y_p = y;
				so_long->x_p = x;
				return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}

static void	flood_fill(char **map, int y, int x)
{
	if (y < 0 || x < 0 || !map[y] || map[y][x] == '\0')
		return ;
	if (map[y][x] == '1' || map[y][x] == 'F')
		return ;
	map[y][x] = 'F';
	flood_fill(map, y + 1, x);
	flood_fill(map, y - 1, x);
	flood_fill(map, y, x + 1);
	flood_fill(map, y, x - 1);
}

static int	path_available(char **map, int height, int width)
{
	int	y;
	int	x;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			if (map[y][x] == 'C' || map[y][x] == 'E')
			{
				return (1);
			}
			x++;
		}
		y++;
	}
	return (0);
}

int	playable_map(t_game *so_long)
{
	char	**cpy_map;

	cpy_map = copy_map(so_long->map, so_long->height);
	if (!cpy_map)
		return (1);
	if (find_player(so_long) == 1)
	{
		free_map_pm(cpy_map);
		return (1);
	}
	flood_fill(cpy_map, so_long->y_p, so_long->x_p);
	if (path_available(cpy_map, so_long->height, so_long->width) == 1)
	{
		print("There is no way to move\n");
		free_map_pm(cpy_map);
		return (1);
	}
	free_map_pm(cpy_map);
	return (0);
}
