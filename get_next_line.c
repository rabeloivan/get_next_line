/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 02:34:44 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/30 17:06:38 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static ssize_t	find_newline_idx(const char *stash)
{
	size_t	offset;

	offset = 0;
	while (stash && stash[offset] && stash[offset] != '\n')
		offset++;
	if (stash && stash[offset] == '\n')
		return ((ssize_t)offset);
	return (NOT_FOUND);
}

static char	*read_to_stash(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes_read;

	if (find_newline_idx(stash) != NOT_FOUND)
		return (stash);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (cleanup(&stash, NULL, NULL));
	bytes_read = 1;
	while (bytes_read > 0 && find_newline_idx(stash) == NOT_FOUND)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == ERROR)
			return (cleanup(&stash, &buffer, NULL));
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		stash = append_to_stash(stash, buffer);
		if (!stash)
			return (cleanup(NULL, &buffer, NULL));
	}
	cleanup(NULL, &buffer, NULL);
	return (stash);
}

static char	*extract_line(const char *stash)
{
	ssize_t	newline_idx;

	if (!stash || !stash[0])
		return (NULL);
	newline_idx = find_newline_idx(stash);
	if (newline_idx != NOT_FOUND)
		return (ft_substr(stash, 0, (size_t)newline_idx + 1));
	else
		return (ft_substr(stash, 0, ft_strlen(stash)));
}

static char	*trim_stash(char *stash, bool *alloc_failed)
{
	ssize_t	newline_idx;
	char	*result;
	size_t	start;
	size_t	len;

	newline_idx = find_newline_idx(stash);
	if (newline_idx == NOT_FOUND)
		return (cleanup(&stash, NULL, NULL));
	start = (size_t)newline_idx + 1;
	len = ft_strlen(stash) - start;
	if (!len)
		return (cleanup(&stash, NULL, NULL));
	result = ft_substr(stash, start, len);
	if (!result)
		*alloc_failed = true;
	cleanup(&stash, NULL, NULL);
	return (result);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	bool		alloc_failed;

	if (BUFFER_SIZE <= 0 || BUFFER_SIZE >= 2147479552)
		return (NULL);
	if (read(fd, NULL, 0) == ERROR)
		return (cleanup(&stash, NULL, NULL));
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
		return (cleanup(&stash, NULL, NULL));
	alloc_failed = false;
	stash = trim_stash(stash, &alloc_failed);
	if (alloc_failed == true)
		return (cleanup(NULL, NULL, &line));
	return (line);
}
