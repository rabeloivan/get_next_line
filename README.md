*This project has been created as part of the 42 curriculum by irabelo.*

# get_next_line

*Reading a line from a file descriptor is way too tedious.*

## Summary

*This activity is about programming a function that returns a line read from a file descriptor.*

## Description

In this project, I implement `get_next_line()`, a function that returns a line read from a file descriptor, to understand how to read data in fixed-size chunks while keeping what was not used yet between function calls.

One of the main concepts explored is **static variables**, which keep their value between function calls. In `get_next_line()`, a static variable stores the data read beyond the end of the returned line, so the next call continues exactly where the previous one stopped.

The implementation follows the requirements of the **mandatory part** and the **bonus part** of the 42 project.

## Table of Contents

- [Function Overview](#function-overview)
  - [Prototype](#prototype)
  - [Parameters](#parameters)
  - [Return Value](#return-value)
  - [Special Cases](#special-cases)
  - [Limitations](#limitations)
  - [Bonus Part](#bonus-part)
- [Algorithm and Data Structures](#algorithm-and-data-structures)
  - [Algorithm Overview](#algorithm-overview)
  - [Static Stash](#static-stash)
  - [Reading with BUFFER_SIZE](#reading-with-buffer_size)
  - [Error Handling](#error-handling)
  - [Memory Management](#memory-management)
  - [Static Array for Multiple File Descriptors](#static-array-for-multiple-file-descriptors)
- [Instructions](#instructions)
  - [Requirements](#requirements)
  - [Compilation](#compilation)
  - [Installation](#installation)
  - [Usage](#usage)
- [Resources](#resources)
  - [Documentation and References](#documentation-and-references)
  - [AI Usage](#ai-usage)

## Function Overview

### Prototype

```c
char	*get_next_line(int fd);
```

### Parameters

The function takes a single parameter:

- `int fd` — the file descriptor to read from.

### Return Value

- **On success** — the line read, including the terminating `\n`, except when the end of the file is reached without one.
- **At end of file or on error** — `NULL`, in the following cases:
  - There is nothing left to read.
  - `fd` is invalid, or a call to `read()` fails.
  - `BUFFER_SIZE` is not a valid value.
  - A memory allocation fails.

**Note:** Because `NULL` is returned in both situations, the return value alone does not tell the end of the file apart from an error.

### Special Cases

#### Last Line Without `\n`

When the file does not end with `\n`, the last line is returned without it.

**Example:**
```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("[%s]", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

With `test.txt` containing `first line\nsecond line\nlast line`:

**Output:**
```
[first line
][second line
][last line]
```

#### Empty File

When the file is empty, the first call returns `NULL`.

#### Standard Input

`get_next_line()` also reads from `STDIN_FILENO`. Each call returns one line typed by the user, until the end of input (`Ctrl+D`).

### Limitations

- **Binary files** — as allowed by the subject, the behavior is undefined. Since the stash is handled as a null-terminated string, a `\0` byte is treated as its end, so the data after it may be lost or returned in a different way depending on `BUFFER_SIZE`.
- **File modified between calls** — as stated in the subject, if the file changes before the end of the file is reached, the behavior is undefined.
- **Switching file descriptors (mandatory part)** — the mandatory part keeps a single stash, so reading from another file descriptor before reaching the end of the current one mixes their data. The bonus part removes this limitation.
- **File descriptor range (bonus part)** — only file descriptors from `0` to `1023` (`MAX_FD - 1`) are supported.

### Bonus Part

The bonus part manages multiple file descriptors at the same time, using a single static variable, as required by the subject. Each file descriptor keeps its own reading state, so calls can alternate between them without losing data.

**Example:**
```c
#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd_a;
	int		fd_b;
	char	*line;
	int		offset;

	fd_a = open("a.txt", O_RDONLY);
	fd_b = open("b.txt", O_RDONLY);
	if (fd_a < 0 || fd_b < 0)
		return (1);
	offset = 0;
	while (offset < 3)
	{
		line = get_next_line(fd_a);
		printf("a: %s", line);
		free(line);
		line = get_next_line(fd_b);
		printf("b: %s", line);
		free(line);
		offset++;
	}
	close(fd_a);
	close(fd_b);
	return (0);
}
```

With `a.txt` containing `a1\na2\na3\n` and `b.txt` containing `b1\nb2\nb3\n`:

**Output:**
```
a: a1
b: b1
a: a2
b: b2
a: a3
b: b3
```

## Algorithm and Data Structures

### Algorithm Overview

`get_next_line()` uses a **stash**: a static string that accumulates the data read from the file descriptor and keeps what was read beyond the returned line for the next call.

The work is split among functions with specific responsibilities, so that reading, splitting the stash and freeing memory are not concentrated in a single function. As required by the subject, the helper functions are in `get_next_line_utils.c`, so `get_next_line.c` contains only `get_next_line()`, and the utils file holds five helpers, the maximum the Norm allows per file:

| Function | File | Responsibility |
| --- | --- | --- |
| `get_next_line()` | `get_next_line.c` | Validates the input, manages the static stash and splits it into the returned line and the rest. |
| `ft_strlen()` | `get_next_line_utils.c` | Calculates the length of a string, returning `0` for `NULL`. |
| `find_newline_idx()` | `get_next_line_utils.c` | Finds the index of the first `\n` in the stash, or returns `NEWLINE_NOT_FOUND` (`-1`). |
| `cleanup()` | `get_next_line_utils.c` | Frees the `stash`, `buffer` and `line` it receives, sets them to `NULL` and returns `NULL`. |
| `read_to_stash()` | `get_next_line_utils.c` | Reads `BUFFER_SIZE` bytes at a time and appends them to the stash, until it contains a `\n` or the end of the file is reached. |
| `ft_strnjoin()` | `get_next_line_utils.c` | Allocates a new string with `str` followed by `count` bytes of `bytes`. With `str` set to `NULL`, it copies `count` bytes. |

At each call, `get_next_line()` goes through the following steps:

1. **Validation** — returns `NULL` if `BUFFER_SIZE` is not between `1` and `INT_MAX`. Then, `read(fd, NULL, 0)` checks that `fd` can be read without consuming any data. If it fails, the `stash` is freed and `NULL` is returned.
2. **Reading** — if the `stash` already contains a `\n`, nothing is read. Otherwise, `read_to_stash()` reads chunks of `BUFFER_SIZE` bytes and appends them to the `stash`, stopping as soon as a `\n` is found or `read()` returns `0` (end of file). If the `stash` is then empty, there is nothing left to read, so it is freed and `NULL` is returned.
3. **Splitting** — the line ends right after the first `\n`, or at the end of the `stash` if there is none. `ft_strnjoin()` copies the line and, if anything remains after it, the rest. The old `stash` is freed and the rest becomes the new `stash`, or `NULL` if nothing remains.

**Example with `BUFFER_SIZE=8` and the file `first line\nsecond line\nlast line`:**
```
Call 1:
  read: "first li"        stash: "first li"
  read: "ne\nsecon"       stash: "first line\nsecon"
  line: "first line\n"    stash: "secon"

Call 2:
  read: "d line\nl"       stash: "second line\nl"
  line: "second line\n"   stash: "l"

Call 3:
  read: "ast line"        stash: "last line"
  read: (end of file)
  line: "last line"       stash: NULL

Call 4:
  read: (end of file)
  return: NULL
```

#### Why a stash?

- `read()` reads a fixed number of bytes and cannot stop at a `\n`, so a chunk usually contains the end of one line and the beginning of the next. The stash keeps that extra data for the next call.
- Using `lseek()` to go back in the file is forbidden by the subject, and would not work with pipes or standard input anyway.
- As required by the subject, the function reads as little as possible: when the `stash` already contains a complete line, it is returned without reading any data from the file.

The alternatives would be reading one byte at a time, which needs no stash but makes one `read()` call per character, or reading the whole file at once, which the subject explicitly forbids and which would block on standard input until the end of input. I chose the stash because it reads in chunks and keeps the number of `read()` calls low.

### Static Stash

**Functions:** `get_next_line()` and `read_to_stash()`.

The stash is declared as `static char *stash;` inside `get_next_line()`. A static local variable with no explicit initializer is zero-initialized, so the stash starts as `NULL`. This happens only once, before the program starts, and the variable keeps its value after the function returns, but it is still only visible inside the function.

#### Why a pointer instead of a static array?

The stash must hold a line of any length while it is being read, so its size is not known at compile time. A pointer to dynamically allocated memory can grow with each chunk read, through `ft_strnjoin()`.

### Reading with `BUFFER_SIZE`

**Function:** `read_to_stash()`.

`BUFFER_SIZE` is defined at compile time with `-D BUFFER_SIZE=<value>`. The headers define it as `42` inside `#ifndef BUFFER_SIZE`, so this default is only used when the flag is not passed.

Each chunk is read into a buffer of `BUFFER_SIZE` bytes. The buffer is not null-terminated: `ft_strnjoin()` receives the number of bytes `read()` returned and copies exactly that many. The buffer is freed at the end of each call to `read_to_stash()`.

A smaller `BUFFER_SIZE` makes more `read()` calls, while a larger one uses more memory per call. The implementation was tested with values from `1` to `10000000`.

#### Why allocate the buffer?

A local array of `BUFFER_SIZE` bytes would be placed on the stack, which has a limited size. With a large `BUFFER_SIZE`, such as `10000000`, it would overflow the stack. Allocating the buffer with `malloc()` avoids this limit.

#### Why limit `BUFFER_SIZE` to `INT_MAX`?

- The same value is passed to `malloc()` as the buffer size and to `read()` as the number of bytes to read, so it must stay within the range that `read()` accepts.
- On Linux, `read()` transfers at most `0x7ffff000` (2,147,479,552) bytes per call, slightly less than `INT_MAX` (see `man 2 read`). A larger `BUFFER_SIZE` would only allocate memory that a single call can never fill.

### Error Handling

**Functions:** `cleanup()`, `read_to_stash()` and `get_next_line()`.

All memory is freed through `cleanup()`, which receives the addresses of the stash, the buffer and the line. Each pointer that is not `NULL` is freed and set to `NULL`, which prevents double frees and dangling pointers. Since it always returns `NULL`, it can be used directly in a `return` statement, such as `return (cleanup(&stash, &buffer, NULL));`. Centralizing the frees in a single function allows consistent error handling throughout the implementation.

- **`read()` fails** — the stash and the buffer are freed, and `NULL` is returned. Because the static stash is set to `NULL`, the next call starts from a clean state.
- **The buffer allocation fails** — `read_to_stash()` frees the stash and returns `NULL`.
- **An allocation fails while appending** — `read_to_stash()` frees the old stash and the buffer before returning `NULL`, so nothing is leaked.
- **An allocation fails while splitting** — if the copy of the line or of the rest fails, `get_next_line()` frees the line and the stash and returns `NULL`, instead of returning a line while silently losing the rest of the stash.

### Memory Management

**Functions:** `get_next_line()`, `read_to_stash()` and `ft_strnjoin()`.

The line returned by `get_next_line()` is newly allocated, so the caller must free it when it is no longer needed.

The stash is freed by the function itself when the end of the file is reached. If the caller stops reading before that, the stash remains allocated:

- **Mandatory part** — calling `get_next_line()` with an invalid file descriptor, such as `-1`, makes `read(fd, NULL, 0)` fail, which frees the stash.
- **Bonus part** — invalid file descriptors are rejected before reaching the stash, so each stash is freed only when the end of its file is reached.

### Static Array for Multiple File Descriptors

**Function:** `get_next_line()` (bonus part).

In the bonus part, the stash becomes `static char *stash[MAX_FD];`, a single static variable, as required by the subject. The file descriptor is used as the index, so each one has its own stash. Static arrays are zero-initialized, so every stash starts as `NULL`.

`MAX_FD` is defined as `1024` in `get_next_line_bonus.h`. In the 42 Linux environment used during development, `sysconf(_SC_OPEN_MAX)` returned `1024`, corresponding to file descriptors in the range `0` to `1023`.

This is a fixed implementation limit and may differ from the actual limit configured on other systems.

**Example:**
```c
#include <stdio.h>
#include <unistd.h>

int	main(void)
{
	long	max_fd;

	max_fd = sysconf(_SC_OPEN_MAX);
	printf("Maximum open files: %ld\n", max_fd);
	return (0);
}
```

**Output:**
```
Maximum open files: 1024
```

**Note:** This program is only used to check the limit and is not part of the project, since `sysconf()` is not an allowed function.

The helper functions are the same as in the mandatory part. Only `get_next_line()` changes, to select the stash of the given file descriptor.

## Instructions

### Requirements

The following tools are required to compile the project:

- `cc` — a C compiler (e.g., Clang on macOS or GCC on Linux).

### Compilation

The subject does not require a `Makefile`, so the project does not build a library or an executable on its own. Its source files are compiled together with a program that calls `get_next_line()`, as shown in [Usage](#usage) below.

| Part | Files |
| --- | --- |
| Mandatory | `get_next_line.c`, `get_next_line_utils.c` and `get_next_line.h`. |
| Bonus | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c` and `get_next_line_bonus.h`. |

### Installation

No installation is required. The source files are compiled directly together with a C program, as shown in [Usage](#usage) below.

### Usage

Include the `get_next_line.h` header in your C program. For example, a `main.c` file:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

static void	read_and_print(int fd)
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

int	main(int argc, char **argv)
{
	int	fd;
	int	i;

	if (argc == 1)
	{
		read_and_print(STDIN_FILENO);
		return (0);
	}
	i = 1;
	while (i < argc)
	{
		fd = open(argv[i], O_RDONLY);
		if (fd < 0)
			return (1);
		read_and_print(fd);
		close(fd);
		i++;
	}
	return (0);
}
```

Assuming `main.c` is located in the root directory of the repository, compile it together with the source files:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=100 main.c get_next_line.c get_next_line_utils.c -o example
```

Create a test file and run the resulting executable:

```sh
printf "first line\nsecond line\nlast line\n" > test.txt
./example test.txt
```

**Output:**
```
first line
second line
last line
```

**Notes:**

- `-D BUFFER_SIZE=100` — sets the number of bytes read by each call to `read()`. If omitted, `BUFFER_SIZE` defaults to `42`, as defined in `get_next_line.h` and `get_next_line_bonus.h`.
- `-o example` — sets the name of the resulting executable.
- **Bonus part** — include `get_next_line_bonus.h` instead, and compile `get_next_line_bonus.c` and `get_next_line_utils_bonus.c`.
- **Standard input** — running `./example` without arguments reads from standard input until `Ctrl+D`.

## Resources

### Documentation and References

#### Official Documentation

- **Linux Manual Pages** — used to understand the behavior, return values and edge cases of the functions and features related to the project:
  - `man 2 read` — how the `read()` system call works, its return values and the end of file.
  - `man 2 open` — opening files and obtaining file descriptors.
  - `man 2 close` — closing file descriptors.
- **42 Documentation** — the project subject was used to check the requirements, allowed functions and the bonus part. The Norm documentation was used as a reference for code style and organization rules.

#### Articles and Online References

- [Dangling, Void, Null and Wild Pointers in C](https://www.geeksforgeeks.org/c/dangling-void-null-wild-pointers/) — GeeksforGeeks article used to understand dangling pointers and why freed pointers are set to `NULL` in `cleanup()`.

#### Video Tutorials

- [De aluno para aluno](https://www.youtube.com/@DeAlunoParaAluno) — YouTube channel used to study the fundamentals of C.
- **Project overviews** — technical explanations and visualizations of the concepts behind `get_next_line`, without code:
  - [understanding get_next_line](https://www.youtube.com/watch?v=-Mt2FdJjVno)

### AI Usage

No AI tools were used to write the project's code. AI was used to learn the concepts behind the project and to review this README.

#### Learning

I used Claude as a tutor. It did not provide code: its explanations used generic examples and visualizations of the concepts, and I implemented the functions myself.

**Topics covered:**

- **Static variables** — how a static local variable keeps its value between calls, and why it allows the stash to persist across calls to `get_next_line()`.
- **Dangling pointers** — what happens when a pointer still holds the address of freed memory, and why `cleanup()` sets each freed pointer to `NULL`.
- **File descriptor limits** — how many file descriptors a process can open, used to choose `MAX_FD` for the bonus part.
- **Memory release** — when the line, the buffer and the stash must be freed, including when an error occurs partway through.
- **`free(NULL)`** — why passing `NULL` to `free()` is safe and does nothing.