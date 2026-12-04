/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:52:12 by irabelo           #+#    #+#             */
/*   Updated: 2026/12/04 18:52:14 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*strjoin_bytes(const char *str, const char *bytes, size_t count)
{
	size_t	len;
	char	*joined;
	size_t	offset;

	len = 0;
	while (str[len])
		len++;
	joined = malloc(len + count + 1);
	if (!joined)
		return (NULL);
	offset = 0;
	while (offset < len)
	{
		joined[offset] = str[offset];
		offset++;
	}
	while (offset < len + count)
	{
		joined[offset] = bytes[offset - len];
		offset++;
	}
	joined[offset] = '\0';
	return (joined);
}

static int	append_stash(char **line, char *stash)
{
	size_t	offset;
	size_t	newline;
	char	*tmp;
	size_t	index;

	offset = 0;
	while (stash[offset] && stash[offset] != '\n')
		offset++;
	newline = (stash[offset] == '\n');
	offset += newline;
	tmp = strjoin_bytes(*line, stash, offset);
	if (!tmp)
		return (ALLOC_ERROR);
	free(*line);
	*line = tmp;
	index = 0;
	while (stash[offset + index])
	{
		stash[index] = stash[offset + index];
		index++;
	}
	stash[index] = '\0';
	return (newline);
}

static ssize_t	fill_stash(int fd, char *stash)
{
	ssize_t	bytes_read;

	bytes_read = read(fd, stash, BUFFER_SIZE);
	if (bytes_read >= END_OF_FILE)
		stash[bytes_read] = '\0';
	return (bytes_read);
}

static char	*cleanup_line(char *line)
{
	free(line);
	return (NULL);
}

char	*extract_line(int fd, char *stash)
{
	char	*line;
	int		status;
	ssize_t	bytes_read;

	line = malloc(1);
	if (!line)
		return (NULL);
	line[0] = '\0';
	while (1)
	{
		status = append_stash(&line, stash);
		if (status == NEWLINE_FOUND)
			return (line);
		if (status == ALLOC_ERROR)
			return (cleanup_line(line));
		bytes_read = fill_stash(fd, stash);
		if (bytes_read == READ_ERROR
			|| (bytes_read == END_OF_FILE && line[0] == '\0'))
			return (cleanup_line(line));
		if (bytes_read == END_OF_FILE)
			return (line);
	}
}
