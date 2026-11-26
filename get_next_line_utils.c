/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 23:49:15 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/25 14:09:56 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	dst_len;
	size_t	space;
	size_t	offset;

	dst_len = 0;
	while (dst_len < size && dst[dst_len])
		dst_len++;
	space = size - dst_len;
	if (!space)
		return (dst_len + ft_strlen(src));
	offset = 0;
	while (offset < space - 1 && src[offset])
	{
		dst[dst_len + offset] = src[offset];
		offset++;
	}
	dst[dst_len + offset] = '\0';
	return (dst_len + ft_strlen(src));
}

char	*append_to_stash(char *stash, const char *buffer, ssize_t bytes_read)
{
	size_t	stash_len;
	size_t	alloc_size;
	char	*new_stash;

	if (!stash)
		stash_len = 0;
	else
		stash_len = ft_strlen(stash);
	alloc_size = stash_len + bytes_read;
	new_stash = malloc(alloc_size + 1);
	if (!new_stash)
		return (NULL);
	new_stash[0] = '\0';
	if (stash)
		ft_strlcat(new_stash, stash, stash_len + 1);
	ft_strlcat(new_stash, buffer, alloc_size + 1);
	free(stash);
	return (new_stash);
}
