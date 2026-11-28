/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:36:21 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/28 02:22:08 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	static char	*stash[MAX_FD];
	char		*line;
	ssize_t		alloc_error;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	if (read(fd, NULL, 0) == ERROR)
		return (cleanup(&stash[fd], NULL, NULL));
	stash[fd] = read_to_stash(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	if (!line)
		return (cleanup(&stash[fd], NULL, NULL));
	alloc_error = 0;
	stash[fd] = trim_stash(stash[fd], &alloc_error);
	if (alloc_error == ERROR)
		return (cleanup(NULL, NULL, &line));
	return (line);
}
