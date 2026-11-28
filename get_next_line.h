/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 02:30:02 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/27 21:40:12 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define ERROR -1
# define NOT_FOUND -1

char	*get_next_line(int fd);

size_t	ft_strlen(const char *s);
ssize_t	find_newline_idx(const char *stash);
char	*append_to_stash(char *stash, const char *buffer);
char	*ft_substr(const char *s, size_t start, size_t len);

#endif
