/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:36:23 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/29 23:53:54 by irabelo          ###   ########.fr       */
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
	char	*new_stash;
	size_t	offset;

	stash_len = ft_strlen(stash);
	new_stash = malloc(stash_len + ft_strlen(buffer) + 1);
	if (!new_stash)
		return (cleanup(&stash, NULL, NULL));
	offset = 0;
	while (stash && stash[offset])
	{
		new_stash[offset] = stash[offset];
		offset++;
	}
	while (buffer && buffer[offset - stash_len])
	{
		new_stash[offset] = buffer[offset - stash_len];
		offset++;
	}
	new_stash[offset] = '\0';
	cleanup(&stash, NULL, NULL);
	return (new_stash);
}

char	*ft_substr(const char *str, size_t start, size_t len)
{
	char	*sub;
	size_t	offset;

	if (!str)
		return (NULL);
	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	offset = 0;
	while (offset < len)
	{
		sub[offset] = str[start + offset];
		offset++;
	}
	sub[offset] = '\0';
	return (sub);
}
