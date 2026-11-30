*This project has been created as part of the 42 curriculum by irabelo.*

# get_next_line

"Reading a line from a file descriptor is way too tedious."

## Summary

"This activity is about programming a function that returns a line read from a file descriptor."

## Description

In this project, I implement my own version of `get_next_line()` function, to understand how to read from a file descriptor as little as possible using a `buffer` as a temporary memory and a `static` variable as a persistent memory to keep what was read between function calls.

## Table of Contents



## Function Overview

### Prototype

```c
char	*get_next_line(int fd):
```

### Parameters

The function takes only one parameter:

- `int fd` — an integer number that represents a file descriptor.

### Return Value

- **On success** — the line read.
- **On error** — `NULL`.

### Supported Values

fd >= 0

## Instructions

### Requirements

The following tools are required to compile the project:

- `cc` — a C compiler (e.g., Clang on macOS or GCC on Linux).

### Compilation

For the mandatory part, run:

```sh
cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c -o get_next_line
```

or

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 main.c get_next_line.c get_next_line_utils.c -o get_next_line
```

For the bonus part, run:

```sh
cc -Wall -Wextra -Werror main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o get_next_line
```

or

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o get_next_line
```

These commands compiles the source file with the `-Wall -Wextra -Werror` flags and creates the `get_next_line` executable.

`-D BUFFER_SIZE=<value>` let you choose the `BUFFER_SIZE` value. This value means how many bytes you want to read each time you call `get_next_line()`.

Note that if you don't pass `-D BUFFER_SIZE=<value>` on the compilation line the value will be 42 as defined in `get_next_line.h` / `get_next_line_bonus.h`.

**Notes:**

- `-D BUFFER_SIZE=<value>` — tells the compiler how many bytes you want to read each time you call `get_next_line()`. If you don't pass `-D BUFFER_SIZE=<value>` on the compilation line the value will be 42 as defined in `get_next_line.h` / `get_next_line_bonus.h`.
- `-o get_next_line` — sets the name of the resulting executable.

### Installation

No installation is required.

### Usage

Include the `get_next_line.h`, `fcntl.h` and `stdio.h` header in your C program. For example, a `main.c` file:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

void	read_and_print(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
}

int	main(int argc, char const *argv[])
{
	int		fd;
	int		offset;

	if (argc == 1)
	{
		read_and_print(STDIN_FILENO);
		return (0);
	}
	offset = 1;
	while (offset < argc)
	{
		fd = open(argv[offset], O_RDONLY);
		if (fd < 0)
			return (1);
		read_and_print(fd);
		close(fd);
		offset++;
	}
	return (0);
}
```

Assuming `main.c` is located in the root directory of the repository, run:

```sh
cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c -o get_next_line
```

Run the resulting executable:

```sh
./get_next_line get_next_line.h
```

**Ouput:**
```
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irabelo <irabelo@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 02:30:02 by irabelo           #+#    #+#             */
/*   Updated: 2026/11/29 23:38:50 by irabelo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <stdint.h>
# include <stdbool.h>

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
```

## Resources

### Documentation and References

#### Official Documentation

- **Linux Manual Pages** — used to understand the behavior, return values and edge cases of the functions and features related to the project:
  - `man 2 read` — how te `read()` system call works, its behavior, error handling, count limits and return values. Specifically how many bytes `read()` will transfer at most (`2,147,479,552`).
  - `man 2 open` — how the `open()` system call works, its behavior