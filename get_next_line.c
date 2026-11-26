/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:49:05 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/26 14:30:48 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static ssize_t	find_newline_idx(const char *buffer)
{
	size_t	offset;

	offset = 0;
	while (buffer[offset])
	{
		if (buffer[offset] == '\n')
			return (offset);
		offset++;
	}
	return (ERROR);
}

char	*get_next_line(int fd)
{
	ssize_t		bytes_read;
	char		*buffer;
	char		*tmp;
	static char	*stash;
	ssize_t		newline_idx;
	char		*line;
	size_t		alloc_size;
	char		*clean_stash;

	if (read(fd, NULL, 0) == ERROR || BUFFER_SIZE <= 0)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	buffer = NULL;
	if (!stash || find_newline_idx(stash) == ERROR)
	{
		buffer = malloc(BUFFER_SIZE + 1);
		if (!buffer)
		{
			free(stash);
			stash = NULL;
			return (NULL);
		}
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == ERROR)
		{
			free(stash);
			stash = NULL;
			free(buffer);
			return (NULL);
		}
	}
	else
		bytes_read = 0;
	while (bytes_read > 0)
	{
		buffer[bytes_read] = '\0';
		tmp = stash;
		stash = append_to_stash(stash, buffer, bytes_read);
		if (!stash)
		{
			free(tmp);
			free(buffer);
			return (NULL);
		}
		tmp = NULL;
		newline_idx = find_newline_idx(stash);
		if (newline_idx != ERROR)
			break ;
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == ERROR)
		{
			free(stash);
			stash = NULL;
			free(buffer);
			return (NULL);
		}
	}
	if (!bytes_read && (!stash || stash[0] == '\0'))
	{
		free(stash);
		stash = NULL;
		free(buffer);
		return (NULL);
	}
	newline_idx = find_newline_idx(stash);
	if (newline_idx != ERROR)
		alloc_size = newline_idx + 2;
	else
		alloc_size = ft_strlen(stash) + 1;
	line = malloc(alloc_size);
	if (!line)
	{
		free(stash);
		stash = NULL;
		free(buffer);
		return (NULL);
	}
	line[0] = '\0';
	ft_strlcat(line, stash, alloc_size);
	if (newline_idx == ERROR)
	{
		free(stash);
		stash = NULL;
		free(buffer);
		return (line);
	}
	clean_stash = malloc(ft_strlen(stash) - newline_idx);
	if (!clean_stash)
	{
		free(stash);
		stash = NULL;
		free(line);
		free(buffer);
		return (NULL);
	}
	clean_stash[0] = '\0';
	ft_strlcat(clean_stash, stash + newline_idx + 1, ft_strlen(stash) - newline_idx);
	free(stash);
	stash = clean_stash;
	free(buffer);
	return (line);
}
