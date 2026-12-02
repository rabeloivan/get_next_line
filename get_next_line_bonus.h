/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:36:19 by irabelo           #+#    #+#             */
/*   Updated: 2026/12/02 13:30:26 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define MAX_FD 1024
# define READ_ERROR -1
# define NEWLINE_NOT_FOUND -1

char	*get_next_line(int fd);

size_t	ft_strlen(const char *str);
ssize_t	find_newline_idx(const char *stash);
char	*cleanup(char **stash, char **buffer, char **line);
char	*ft_strnjoin(const char *str, const char *bytes, size_t count);
char	*read_to_stash(int fd, char *stash);

#endif
