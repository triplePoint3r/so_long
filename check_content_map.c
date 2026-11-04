/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_content_map.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:38:02 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 21:18:58 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	check_wall(t_game *so_long)
{
	int	row;
	int	col;

	col = 0;
	while (col < so_long->width)
	{
		if (so_long->map[0][col] != '1'
			|| so_long->map[so_long->height - 1][col] != '1')
			return (1);
		col++;
	}
	row = 0;
	while (row < so_long->height)
	{
		if (so_long->map[row][0] != '1'
			|| so_long->map[row][so_long->width - 1] != '1')
			return (1);
		row++;
	}
	return (0);
}

static int	check_chars_of_map(t_game *so_long)
{
	int	i;
	int	j;

	i = 0;
	while (so_long->map[i] && i < so_long->height)
	{
		j = 0;
		while (so_long->map[i][j] && j < so_long->width)
		{
			if (so_long->map[i][j] != '1'
				&& so_long->map[i][j] != 'E'
				&& so_long->map[i][j] != 'P'
				&& so_long->map[i][j] != '0'
				&& so_long->map[i][j] != 'C')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

static int	num_of_map_elements(t_game *so_long, char c)
{
	int	num_eleme;
	int	i;
	int	j;

	i = 0;
	num_eleme = 0;
	while (so_long->map[i] && i < so_long->height)
	{
		j = 0;
		while (so_long->map[i][j] && j < so_long->width)
		{
			if (so_long->map[i][j] == c)
			{
				num_eleme++;
			}
			j++;
		}
		i++;
	}
	return (num_eleme);
}

int	check_content_map(t_game *so_long)
{
	if (check_wall(so_long) == 1)
	{
		print("The map not surrounded by walls");
		return (1);
	}
	if (check_chars_of_map(so_long) == 1)
	{
		print("The map don't have valide char 1,0,E,C,P");
		return (1);
	}
	if (num_of_map_elements(so_long, 'E') != 1
		|| num_of_map_elements(so_long, 'P') != 1
		|| num_of_map_elements(so_long, 'C') < 1)
	{
		print("The map must have 1 exit, 1 player, and at least 1 collectible");
		return (1);
	}
	so_long->num_of_collectables = num_of_map_elements(so_long, 'C');
	return (0);
}
