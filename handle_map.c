/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 20:37:16 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 22:22:58 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	*copy_line_of_map(char *gnl, int row, int height)
{
	char	*line;
	int		len;

	if (!gnl)
		return (NULL);
	len = line_len_no_nl(gnl);
	if (len == 0)
		return (NULL);
	if ((row + 1) == height)
	{
		if (line_len_no_nl(gnl) != (int)ft_strlen(gnl))
		{
			return (NULL);
		}
	}
	line = ft_calloc(len + 1, sizeof(char));
	if (!line)
		return (NULL);
	ft_strlcpy(line, gnl, len + 1);
	return (line);
}

static int	save_map(int height, char *file, t_game *so_long)
{
	int		row;
	int		fd;
	char	*line;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (1);
	row = 0;
	while (row < height)
	{
		line = get_next_line(fd);
		so_long->map[row] = copy_line_of_map(line, row, height);
		free(line);
		if (!so_long->map[row])
		{
			close(fd);
			get_next_line(-1);
			return (1);
		}
		row++;
	}
	so_long->map[height] = NULL;
	close(fd);
	return (0);
}

static int	get_width_and_check_rec(char *file, t_game *so_long)
{
	int		fd;
	char	*line;
	int		width;

	fd = open(file, O_RDONLY);
	line = get_next_line(fd);
	if (free_close(fd, &line, 2) == 1)
		return (1);
	width = line_len_no_nl(line);
	while (line)
	{
		if (line_len_no_nl(line) != width)
		{
			free_close(fd, &line, 7);
			get_next_line(-1);
			return (1);
		}
		free(line);
		line = get_next_line(fd);
	}
	so_long->width = width;
	close(fd);
	return (0);
}

static int	get_height(char *file, t_game *so_long)
{
	int		fd;
	char	*line;
	int		height;

	fd = open(file, O_RDONLY);
	line = get_next_line(fd);
	if (free_close(fd, &line, 2) == 1)
		return (1);
	height = 0;
	while (line)
	{
		if (line_len_no_nl(line) == 0)
		{
			free_close(fd, &line, 7);
			get_next_line(-1);
			return (1);
		}
		height++;
		free(line);
		line = get_next_line(fd);
	}
	so_long->height = height;
	close(fd);
	return (0);
}

int	map(char *file, t_game **so_long)
{
	if (get_height(file, *so_long) == 1)
	{
		print("There is a blank line.");
		return (1);
	}
	if (get_width_and_check_rec(file, *so_long) == 1)
	{
		print("The map is not rectangular.");
		return (1);
	}
	(*so_long)->map = ft_calloc((*so_long)->height + 1, sizeof(char *));
	if ((*so_long)->map == NULL)
		return (1);
	if (save_map((*so_long)->height, file, (*so_long)) == 1)
	{
		print("The map was not stored.");
		return (1);
	}
	return (0);
}
