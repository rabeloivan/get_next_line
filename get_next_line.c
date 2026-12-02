/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 02:34:44 by irabelo           #+#    #+#             */
/*   Updated: 2026/12/02 13:25:22 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*stash;
	size_t		len;
	char		*line;
	char		*rest;

	if (BUFFER_SIZE <= 0 || BUFFER_SIZE > INT_MAX)
		return (NULL);
	if (read(fd, NULL, 0) == READ_ERROR)
		return (cleanup(&stash, NULL, NULL));
	stash = read_to_stash(fd, stash);
	if (!stash || !stash[0])
		return (cleanup(&stash, NULL, NULL));
	len = ft_strlen(stash);
	if (find_newline_idx(stash) != NEWLINE_NOT_FOUND)
		len = find_newline_idx(stash) + 1;
	line = ft_strnjoin(NULL, stash, len);
	rest = NULL;
	if (line && stash[len])
		rest = ft_strnjoin(NULL, stash + len, ft_strlen(stash + len));
	if (stash[len] && !rest)
		cleanup(NULL, NULL, &line);
	cleanup(&stash, NULL, NULL);
	stash = rest;
	return (line);
}
