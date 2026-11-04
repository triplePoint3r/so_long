/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:37:11 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 21:07:44 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_file(char *file)
{
	int			len;
	int			fd;
	char		*line;

	len = ft_strlen(file);
	if (len == 0 || len < 4)
		print_and_exit("File name rejected.\n");
	len -= 4;
	if (ft_strncmp(file + len, ".ber", 4) != 0)
		print_and_exit("The file extension is rejected.\n");
	fd = open(file, O_RDONLY);
	if (fd == -1)
		print_and_exit("The file is not found.\n");
	line = get_next_line(fd);
	if (line == NULL)
	{
		close(fd);
		print_and_exit("The file is empty.\n");
	}
	get_next_line(-1);
	free(line);
	close(fd);
}

static void	init_game(t_game *game)
{
	if (!game)
		return ;
	game->map = NULL;
	game->height = 0;
	game->width = 0;
	game->x_p = 0;
	game->y_p = 0;
	game->count_move = 0;
	game->num_of_collectables = 0;
	game->last_dir = 1;
	game->mlxg.mlx = NULL;
	game->mlxg.win = NULL;
	game->mlxg.img_w = NULL;
	game->mlxg.img_f = NULL;
	game->mlxg.img_e = NULL;
	game->mlxg.img_c = NULL;
	game->mlxg.img_p_left = NULL;
	game->mlxg.img_p_right = NULL;
	game->mlxg.img_p_up = NULL;
	game->mlxg.img_p_down = NULL;
	game->mlxg.w = 0;
	game->mlxg.h = 0;
}

int	main(int argc, char **argv)
{
	t_game	*so_long_game;

	if (argc != 2)
	{
		print("insert map file.");
		return (1);
	}
	check_file(argv[1]);
	so_long_game = malloc(sizeof(t_game));
	if (!so_long_game)
		return (1);
	init_game(so_long_game);
	if (map(argv[1], &so_long_game) == 1)
		return (free_so_long(&so_long_game));
	if (check_content_map(so_long_game) == 1)
		return (free_so_long(&so_long_game));
	if (playable_map(so_long_game) == 1)
		return (free_so_long(&so_long_game));
	start_mlx(so_long_game);
	free_so_long(&so_long_game);
	return (0);
}
