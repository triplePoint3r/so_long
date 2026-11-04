/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_key.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:37:21 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 21:56:24 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	close_game(void *param)
{
	t_game	*g;

	g = param;
	mlx_loop_end(g->mlxg.mlx);
	return (0);
}

int	when_press(int keycode, void *param)
{
	t_game	*so;

	so = param;
	if (keycode == 0xff1b)
	{
		mlx_loop_end(so->mlxg.mlx);
		return (0);
	}
	else
		move(keycode, so);
	fill_window(so);
	if (keycode == 0x0077 || keycode == 0x0073
		|| keycode == 0x0061 || keycode == 0x0064)
	{
		so->last_dir = keycode;
		fill_player(so, keycode);
	}
	else
		fill_player(so, so->last_dir);
	return (0);
}
