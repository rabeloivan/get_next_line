/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:36:23 by irabelo           #+#    #+#             */
/*   Updated: 2026/12/02 13:29:55 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str && str[len])
		len++;
	return (len);
}

ssize_t	find_newline_idx(const char *stash)
{
	size_t	offset;

	offset = 0;
	while (stash && stash[offset] && stash[offset] != '\n')
		offset++;
	if (stash && stash[offset] == '\n')
		return (offset);
	return (NEWLINE_NOT_FOUND);
}

char	*cleanup(char **stash, char **buffer, char **line)
{
	if (stash && *stash)
	{
		free(*stash);
		*stash = NULL;
	}
	if (buffer && *buffer)
	{
		free(*buffer);
		*buffer = NULL;
	}
	if (line && *line)
	{
		free(*line);
		*line = NULL;
	}
	return (NULL);
}

char	*ft_strnjoin(const char *str, const char *bytes, size_t count)
{
	size_t	str_len;
	char	*result;
	size_t	offset;

	str_len = ft_strlen(str);
	result = malloc(str_len + count + 1);
	if (!result)
		return (NULL);
	offset = 0;
	while (offset < str_len)
	{
		result[offset] = str[offset];
		offset++;
	}
	while (offset < str_len + count)
	{
		result[offset] = bytes[offset - str_len];
		offset++;
	}
	result[offset] = '\0';
	return (result);
}

char	*read_to_stash(int fd, char *stash)
{
	char	*buffer;
	ssize_t	bytes_read;
	char	*joined;

	buffer = malloc((size_t)BUFFER_SIZE);
	if (!buffer)
		return (cleanup(&stash, NULL, NULL));
	bytes_read = 1;
	while (bytes_read > 0
		&& find_newline_idx(stash) == NEWLINE_NOT_FOUND)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == READ_ERROR)
			return (cleanup(&stash, &buffer, NULL));
		if (bytes_read == 0)
			break ;
		joined = ft_strnjoin(stash, buffer, bytes_read);
		cleanup(&stash, NULL, NULL);
		stash = joined;
		if (!stash)
			return (cleanup(NULL, &buffer, NULL));
	}
	cleanup(NULL, &buffer, NULL);
	return (stash);
}
