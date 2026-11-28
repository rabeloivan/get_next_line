/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 02:34:44 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/27 23:02:41 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*cleanup(char **stash, char **buffer, char **line)
{
	if (stash && *stash)
	{
		free(*stash);
		*stash = NULL;
	}
	if (buffer && *buffer)
		free(*buffer);
	if (line && *line)
		free(*line);
	return (NULL);
}

static char	*read_to_stash(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes_read;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (cleanup(&stash, NULL, NULL));
	bytes_read = 1;
	while (bytes_read > 0 && find_newline_idx(stash) == NOT_FOUND)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == ERROR)
			return (cleanup(&stash, &buffer, NULL));
		buffer[bytes_read] = '\0';
		stash = append_to_stash(stash, buffer);
		if (!stash)
			return (cleanup(NULL, &buffer, NULL));
	}
	free(buffer);
	return (stash);
}

static char	*extract_line(char *stash)
{
	ssize_t	newline_idx;

	if (!stash || !stash[0])
		return (NULL);
	newline_idx = find_newline_idx(stash);
	if (newline_idx != NOT_FOUND)
		return (ft_substr(stash, 0, newline_idx + 1));
	else
		return (ft_substr(stash, 0, ft_strlen(stash)));
}

static char	*trim_stash(char *stash, ssize_t *alloc_error)
{
	ssize_t	newline_idx;
	char	*result;

	newline_idx = find_newline_idx(stash);
	if (newline_idx == NOT_FOUND)
		return (cleanup(&stash, NULL, NULL));
	result = ft_substr(stash, newline_idx + 1,
			ft_strlen(stash) - newline_idx - 1);
	if (!result)
		*alloc_error = ERROR;
	free(stash);
	return (result);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	ssize_t		alloc_error;

	if (BUFFER_SIZE <= 0)
		return (NULL);
	if (read(fd, NULL, 0) == ERROR)
		return (cleanup(&stash, NULL, NULL));
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
		return (cleanup(&stash, NULL, NULL));
	alloc_error = 0;
	stash = trim_stash(stash, &alloc_error);
	if (alloc_error == ERROR)
		return (cleanup(NULL, NULL, &line));
	return (line);
}
