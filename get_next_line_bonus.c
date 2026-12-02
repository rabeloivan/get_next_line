/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:36:21 by irabelo           #+#    #+#             */
/*   Updated: 2026/12/02 13:41:19 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	*stash[MAX_FD];
	size_t		len;
	char		*line;
	char		*rest;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0 || BUFFER_SIZE > INT_MAX)
		return (NULL);
	if (read(fd, NULL, 0) == READ_ERROR)
		return (cleanup(&stash[fd], NULL, NULL));
	stash[fd] = read_to_stash(fd, stash[fd]);
	if (!stash[fd] || !stash[fd][0])
		return (cleanup(&stash[fd], NULL, NULL));
	len = ft_strlen(stash[fd]);
	if (find_newline_idx(stash[fd]) != NEWLINE_NOT_FOUND)
		len = find_newline_idx(stash[fd]) + 1;
	line = ft_strnjoin(NULL, stash[fd], len);
	rest = NULL;
	if (line && stash[fd][len])
		rest = ft_strnjoin(NULL, stash[fd] + len, ft_strlen(stash[fd] + len));
	if (stash[fd][len] && !rest)
		cleanup(NULL, NULL, &line);
	cleanup(&stash[fd], NULL, NULL);
	stash[fd] = rest;
	return (line);
}
