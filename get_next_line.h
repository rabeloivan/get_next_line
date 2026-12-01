/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 02:30:02 by irabelo           #+#    #+#             */
/*   Updated: 2026/12/01 12:25:26 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>
# include <limits.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define ERROR -1
# define NOT_FOUND -1

char	*get_next_line(int fd);

size_t	ft_strlen(const char *str);
char	*cleanup(char **stash, char **buffer, char **line);
char	*append_to_stash(char *stash, const char *buffer);
char	*ft_substr(const char *str, size_t start, size_t len);

#endif
