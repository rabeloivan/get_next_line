/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:52:09 by irabelo           #+#    #+#             */
/*   Updated: 2026/12/06 00:37:18 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define MAX_FD 128
# define READ_ERROR -1
# define ALLOC_ERROR -1
# define NEWLINE_FOUND 1
# define END_OF_FILE 0

/* get_next_line_bonus.c */
char	*get_next_line(int fd);

/* get_next_line_utils_bonus.c */
char	*extract_line(int fd, char *stash);

#endif
