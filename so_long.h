/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:36:38 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 21:02:22 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "include/minilibx-linux/mlx.h"
# include "include/libft/libft.h"
# include "include/libft/ft_printf.h"
# include "include/libft/get_next_line.h"
# include <fcntl.h>

typedef struct s_window
{
	void	*mlx;
	void	*win;

	void	*img_p_up;
	void	*img_p_down;
	void	*img_p_right;
	void	*img_p_left;
	void	*img_w;
	void	*img_f;
	void	*img_c;
	void	*img_e;
	int		w;
	int		h;

}	t_window;

typedef struct s_game
{
	char		**map;
	int			width;
	int			height;
	int			num_of_collectables;
	int			x_p;
	int			y_p;
	int			last_dir;
	int			count_move;
	t_window	mlxg;

}	t_game;

void	print(char *msg);
void	print_and_exit(char *msg);
int		line_len_no_nl(const char *s);
int		free_close(int fd, char **line, int flag);
void	free_map_pm(char **map);
void	free_map(t_game *g);
int		free_so_long(t_game **g);
int		map(char *file, t_game **so_long);
int		check_content_map(t_game *so_long);
int		playable_map(t_game *so_long);
int		start_mlx(t_game *so_long);
void	fill_window(t_game *so_long);
void	fill_player(t_game *g, int direction);
int		when_press(int keycode, void *param);
int		close_game(void *param);
void	move(int key, t_game *so);

#endif
