/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_mlx.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:36:33 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 22:57:46 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	init_image(t_game *g)
{
	g->mlxg.img_w = mlx_xpm_file_to_image(g->mlxg.mlx,
			"assets/wall.xpm", &g->mlxg.w, &g->mlxg.h);
	g->mlxg.img_f = mlx_xpm_file_to_image(g->mlxg.mlx,
			"assets/floor.xpm", &g->mlxg.w, &g->mlxg.h);
	g->mlxg.img_e = mlx_xpm_file_to_image(g->mlxg.mlx,
			"assets/exit.xpm", &g->mlxg.w, &g->mlxg.h);
	g->mlxg.img_c = mlx_xpm_file_to_image(g->mlxg.mlx,
			"assets/collect.xpm", &g->mlxg.w, &g->mlxg.h);
	g->mlxg.img_p_left = mlx_xpm_file_to_image(g->mlxg.mlx,
			"assets/player_left.xpm", &g->mlxg.w, &g->mlxg.h);
	g->mlxg.img_p_right = mlx_xpm_file_to_image(g->mlxg.mlx,
			"assets/player_right.xpm", &g->mlxg.w, &g->mlxg.h);
	g->mlxg.img_p_up = mlx_xpm_file_to_image(g->mlxg.mlx,
			"assets/player_up.xpm", &g->mlxg.w, &g->mlxg.h);
	g->mlxg.img_p_down = mlx_xpm_file_to_image(g->mlxg.mlx,
			"assets/player_down.xpm", &g->mlxg.w, &g->mlxg.h);
}

static int	init_window_and_image(t_game *g)
{
	if (!g)
		return (1);
	g->mlxg.mlx = mlx_init();
	g->mlxg.win = mlx_new_window(g->mlxg.mlx,
			g->width * 64, g->height * 64,
			"so_long");
	if (!g->mlxg.mlx || !g->mlxg.win)
		return (1);
	init_image(g);
	if (!g->mlxg.img_w || ! g->mlxg.img_f || !g->mlxg.img_e || !g->mlxg.img_c
		|| !g->mlxg.img_p_left || ! g->mlxg.img_p_right
		|| !g->mlxg.img_p_up || !g->mlxg.img_p_down)
		return (1);
	return (0);
}

void	fill_window(t_game *g)
{
	int	i;
	int	j;

	mlx_clear_window(g->mlxg.mlx, g->mlxg.win);
	i = 0;
	while (g->map[i])
	{
		j = 0;
		while (g->map[i][j])
		{
			mlx_put_image_to_window(g->mlxg.mlx,
				g->mlxg.win, g->mlxg.img_f, j * 64, i * 64);
			if (g->map[i][j] == '1')
				mlx_put_image_to_window(g->mlxg.mlx,
					g->mlxg.win, g->mlxg.img_w, j * 64, i * 64);
			if (g->map[i][j] == 'E')
				mlx_put_image_to_window(g->mlxg.mlx,
					g->mlxg.win, g->mlxg.img_e, j * 64, i * 64);
			if (g->map[i][j] == 'C')
				mlx_put_image_to_window(g->mlxg.mlx,
					g->mlxg.win, g->mlxg.img_c, j * 64, i * 64);
			j++;
		}
		i++;
	}
}

void	fill_player(t_game *g, int direction)
{
	if (!g || !g->mlxg.mlx || !g->mlxg.win)
		return ;
	if (direction == 1)
		mlx_put_image_to_window(g->mlxg.mlx, g->mlxg.win,
			g->mlxg.img_p_right, g->x_p * 64, g->y_p * 64);
	else if (direction == 0x0077)
		mlx_put_image_to_window(g->mlxg.mlx, g->mlxg.win,
			g->mlxg.img_p_up, g->x_p * 64, g->y_p * 64);
	else if (direction == 0x0073)
		mlx_put_image_to_window(g->mlxg.mlx, g->mlxg.win,
			g->mlxg.img_p_down, g->x_p * 64, g->y_p * 64);
	else if (direction == 0x0061)
		mlx_put_image_to_window(g->mlxg.mlx, g->mlxg.win,
			g->mlxg.img_p_left, g->x_p * 64, g->y_p * 64);
	else if (direction == 0x0064)
		mlx_put_image_to_window(g->mlxg.mlx, g->mlxg.win,
			g->mlxg.img_p_right, g->x_p * 64, g->y_p * 64);
}

int	start_mlx(t_game *so_long)
{
	if (init_window_and_image(so_long) == 1)
		return (1);
	mlx_hook(so_long->mlxg.win, 2, 1L << 0, when_press, so_long);
	mlx_hook(so_long->mlxg.win, 17, 0, close_game, so_long);
	fill_window(so_long);
	fill_player(so_long, 1);
	mlx_loop(so_long->mlxg.mlx);
	return (0);
}
