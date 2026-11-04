/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   play_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:37:05 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 22:31:45 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	check_it_wall(t_game *so, int new_y, int new_x)
{
	if (so->map[new_y][new_x] == '1')
		return (1);
	return (0);
}

static void	new_position(t_game *so, int new_y, int new_x)
{
	so->y_p = new_y;
	so->x_p = new_x;
	so->count_move++;
	ft_printf("Moves: %d\n", so->count_move);
}

static void	swap_object(t_game *so)
{
	int	y;
	int	x;

	y = so->y_p;
	x = so->x_p;
	if (so->map[y][x] == 'C')
	{
		so->map[y][x] = '0';
		so->num_of_collectables--;
	}
	if (so->map[y][x] == 'E')
	{
		if (so->num_of_collectables == 0)
		{
			ft_printf("\n🎉 Congratulations! You completed the game\n");
			mlx_loop_end(so->mlxg.mlx);
		}
		return ;
	}
	return ;
}

void	move(int key, t_game *so)
{
	if (key == 0x0077)
	{
		if (check_it_wall(so, so->y_p - 1, so->x_p) == 0)
			new_position(so, so->y_p - 1, so->x_p);
	}
	else if (key == 0x0073)
	{
		if (check_it_wall(so, so->y_p + 1, so->x_p) == 0)
			new_position(so, so->y_p + 1, so->x_p);
	}
	else if (key == 0x0061)
	{
		if (check_it_wall(so, so->y_p, so->x_p - 1) == 0)
			new_position(so, so->y_p, so->x_p - 1);
	}
	else if (key == 0x0064)
	{
		if (check_it_wall(so, so->y_p, so->x_p + 1) == 0)
			new_position(so, so->y_p, so->x_p + 1);
	}
	else
		return ;
	swap_object(so);
	return ;
}
