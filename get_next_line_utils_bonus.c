/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:36:23 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/28 02:23:26 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s && s[len])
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
		return ((ssize_t)offset);
	return (NOT_FOUND);
}

char	*append_to_stash(char *stash, const char *buffer)
{
	char	*result;
	size_t	offset;

	result = malloc(ft_strlen(stash) + ft_strlen(buffer) + 1);
	if (!result)
		return (free(stash), NULL);
	offset = 0;
	while (stash && stash[offset])
	{
		result[offset] = stash[offset];
		offset++;
	}
	while (buffer && buffer[offset - ft_strlen(stash)])
	{
		result[offset] = buffer[offset - ft_strlen(stash)];
		offset++;
	}
	result[offset] = '\0';
	free(stash);
	return (result);
}

char	*ft_substr(const char *s, size_t start, size_t len)
{
	char	*result;
	size_t	offset;

	if (!s)
		return (NULL);
	result = malloc(len + 1);
	if (!result)
		return (NULL);
	offset = 0;
	while (offset < len)
	{
		result[offset] = s[start + offset];
		offset++;
	}
	result[offset] = '\0';
	return (result);
}
