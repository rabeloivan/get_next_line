/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:36:23 by irabelo           #+#    #+#             */
/*   Updated: 2026/12/01 12:47:17 by irabelo          ###   ########.fr       */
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

char	*append_to_stash(char *stash, const char *buffer)
{
	size_t	stash_len;
	char	*result;
	size_t	offset;

	stash_len = ft_strlen(stash);
	result = malloc(stash_len + ft_strlen(buffer) + 1);
	if (!result)
		return (cleanup(&stash, NULL, NULL));
	offset = 0;
	while (stash && stash[offset])
	{
		result[offset] = stash[offset];
		offset++;
	}
	while (buffer && buffer[offset - stash_len])
	{
		result[offset] = buffer[offset - stash_len];
		offset++;
	}
	result[offset] = '\0';
	cleanup(&stash, NULL, NULL);
	return (result);
}

char	*ft_substr(const char *str, size_t start, size_t len)
{
	char	*result;
	size_t	offset;

	if (!str)
		return (NULL);
	result = malloc(len + 1);
	if (!result)
		return (NULL);
	offset = 0;
	while (offset < len)
	{
		result[offset] = str[start + offset];
		offset++;
	}
	result[offset] = '\0';
	return (result);
}
