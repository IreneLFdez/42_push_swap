/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 12:37:20 by helemart          #+#    #+#             */
/*   Updated: 2026/10/16 12:38:00 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*free_null(char **buffer1, char **buffer2)
{
	if (buffer1)
	{
		if (*buffer1)
		{
			free(*buffer1);
			*buffer1 = NULL;
		}
	}
	if (buffer2)
	{
		if (*buffer2)
		{
			free(*buffer2);
			*buffer2 = NULL;
		}
	}
	return (NULL);
}

void	*read_line(int fd, char **stash, char **buffer, ssize_t *bytes_read)
{
	char	*temp;

	*bytes_read = read(fd, *buffer, BUFFER_SIZE);
	if (*bytes_read < 0)
		return (free_null(stash, buffer));
	if (*bytes_read > 0)
	{
		(*buffer)[*bytes_read] = '\0';
		if (!*stash)
		{
			*stash = ft_strdup_gnl(*buffer);
			if (!*stash)
				return (free_null(stash, buffer));
		}
		else
		{
			temp = ft_strjoin_gnl(*stash, *buffer);
			if (!temp)
				return (free_null(stash, buffer));
			free(*stash);
			*stash = temp;
		}
	}
	return (*stash);
}

void	*append_line(ssize_t bytes_read, char **stash)
{
	char	*line_read;
	char	*temp;
	int		pos_n;

	pos_n = search(*stash, '\n');
	if (pos_n < 0 && bytes_read == 0)
	{
		line_read = ft_strdup_gnl(*stash);
		free_null(stash, NULL);
		return (line_read);
	}
	line_read = ft_substr_gnl(*stash, 0, pos_n + 1);
	if (!line_read)
		return (free_null(stash, NULL));
	if (pos_n + 1 == search(*stash, '\0'))
		return (free_null(stash, NULL), line_read);
	temp = ft_substr_gnl(*stash, pos_n + 1, search(*stash, '\0') - pos_n - 1);
	if (!temp)
		return (free_null(&line_read, stash));
	free(*stash);
	*stash = temp;
	if (!stash)
		return (free_null(stash, NULL));
	return (line_read);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	char		*line;
	ssize_t		bytes_read;

	if (BUFFER_SIZE > (size_t) - 1 || BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	buffer = ft_calloc_gnl(BUFFER_SIZE + 1);
	if (!buffer)
		return (free_null(&buffer, NULL));
	bytes_read = 1;
	while (bytes_read != 0 && search(stash, '\n') < 0)
	{
		read_line(fd, &stash, &buffer, &bytes_read);
		if (bytes_read < 0)
			return (free_null(&buffer, &stash));
		if (!stash && bytes_read != 0)
			return (free_null(&buffer, NULL));
	}
	free_null(&buffer, NULL);
	line = append_line(bytes_read, &stash);
	if (!line)
		return (free_null(&stash, &line));
	return (line);
}
