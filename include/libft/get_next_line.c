/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zshkukan <zshkukan@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 15:48:38 by zshkukan          #+#    #+#             */
/*   Updated: 2026/01/21 23:00:58 by zshkukan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	cpy_to_rem(char **rem, char *buff)
{
	char	*tmp;

	if (!*rem)
	{
		*rem = malloc(1);
		if (!*rem)
			return (0);
		(*rem)[0] = '\0';
	}
	tmp = ft_gnl_strjoin(*rem, buff);
	if (!tmp)
		return (0);
	free(*rem);
	*rem = tmp;
	return (1);
}

static int	free_helper_read(char *buffer, int ret)
{
	if (buffer)
		free(buffer);
	return (ret);
}

static int	read_file(char **rem, int fd)
{
	char		*buffer;
	ssize_t		numb;

	buffer = (char *)malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	while (!*rem || !ft_gnl_strchr(*rem, '\n'))
	{
		numb = read(fd, buffer, BUFFER_SIZE);
		if (numb == 0 || numb < 0)
			return (free_helper_read(buffer, numb));
		buffer[numb] = '\0';
		if (cpy_to_rem(rem, buffer) == 0)
			return (free_helper_read(buffer, -1));
		if (ft_gnl_strchr(*rem, '\n'))
			return (free_helper_read(buffer, 1));
	}
	return (free_helper_read(buffer, 1));
}

static char	*extract_line(char **rem)
{
	char	*line;
	char	*tmp;
	int		len;

	if (ft_gnl_strchr(*rem, '\n'))
	{
		len = ft_gnl_strchr(*rem, '\n') - *rem + 1;
		line = (char *)malloc((len + 1) * sizeof(char));
		if (!line)
			return (NULL);
		ft_gnl_strlcpy(line, *rem, len);
		tmp = ft_gnl_strjoin(*rem + len, "\0");
		if (!tmp)
			return (free_helper_gnl(&line));
		free(*rem);
		*rem = tmp;
		return (line);
	}
	line = (char *)malloc(ft_gnl_strlen(*rem) + 1);
	if (!line)
		return (NULL);
	ft_gnl_strlcpy(line, *rem, ft_gnl_strlen(*rem));
	free(*rem);
	*rem = NULL;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*rem;
	char		*line;
	int			check;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		return (free_helper_gnl(&rem));
	}
	check = read_file(&rem, fd);
	if (check < 0)
		return (free_helper_gnl(&rem));
	if (check == 0)
	{
		if (ft_gnl_strlen(rem) == 0)
			return (free_helper_gnl(&rem));
	}
	line = extract_line(&rem);
	if (line == NULL)
		return (free_helper_gnl(&rem));
	return (line);
}
