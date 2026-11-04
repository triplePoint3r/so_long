/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:38:12 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 21:53:16 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	free_close(int fd, char **line, int flag)
{
	if (flag == 2)
	{
		if (fd != -1 && (*line) != NULL && flag == 2)
			return (0);
		else if (fd == -1 && (*line) == NULL && flag == 2)
			return (1);
		else if (fd != -1 && (*line) == NULL && flag == 2)
		{
			close(fd);
			return (1);
		}
	}
	if (flag == 7)
	{
		free((*line));
		close(fd);
		return (1);
	}
	return (0);
}

void	free_map_pm(char **map)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

void	free_map(t_game *g)
{
	int	i;

	if (!g || !g->map)
		return ;
	i = 0;
	while (g->map[i])
	{
		free(g->map[i]);
		i++;
	}
	free(g->map);
	g->map = NULL;
}

static void	free_mlx(t_game *g)
{
	if (g->mlxg.mlx)
	{
		if (g->mlxg.img_w)
			mlx_destroy_image(g->mlxg.mlx, g->mlxg.img_w);
		if (g->mlxg.img_c)
			mlx_destroy_image(g->mlxg.mlx, g->mlxg.img_c);
		if (g->mlxg.img_f)
			mlx_destroy_image(g->mlxg.mlx, g->mlxg.img_f);
		if (g->mlxg.img_e)
			mlx_destroy_image(g->mlxg.mlx, g->mlxg.img_e);
		if (g->mlxg.img_p_down)
			mlx_destroy_image(g->mlxg.mlx, g->mlxg.img_p_down);
		if (g->mlxg.img_p_left)
			mlx_destroy_image(g->mlxg.mlx, g->mlxg.img_p_left);
		if (g->mlxg.img_p_right)
			mlx_destroy_image(g->mlxg.mlx, g->mlxg.img_p_right);
		if (g->mlxg.img_p_up)
			mlx_destroy_image(g->mlxg.mlx, g->mlxg.img_p_up);
		if (g->mlxg.win)
			mlx_destroy_window(g->mlxg.mlx, g->mlxg.win);
		mlx_destroy_display(g->mlxg.mlx);
		free(g->mlxg.mlx);
	}
}

int	free_so_long(t_game **g)
{
	if (!g || !*g)
		return (1);
	free_map(*g);
	free_mlx(*g);
	free(*g);
	*g = NULL;
	return (1);
}
