*This project has been created as part of the 42 curriculum by irabelo.*

# get_next_line

*Reading a line from a file descriptor is way too tedious.*

## Summary

*This activity is about programming a function that returns a line read from a file descriptor.*

## Description

In this project, I implement `get_next_line()`, a function that returns a line read from a file descriptor, to understand how to read data in fixed-size chunks while keeping what was not used yet between function calls.

One of the main concepts explored is **static variables**, which keep their value between function calls. In `get_next_line()`, a static buffer stores the bytes read beyond the end of the returned line, so the next call continues exactly where the previous one stopped.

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
  - [Building the Line](#building-the-line)
  - [Reading with BUFFER_SIZE](#reading-with-buffer_size)
  - [Status Codes and Error Handling](#status-codes-and-error-handling)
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

- **On success** — a newly allocated string containing the line read, including the terminating `\n`, except when the end of the file is reached without one.
- **At end of file or on error** — `NULL`, in the following cases:
  - There is nothing left to read.
  - `fd` is invalid, or a call to `read()` fails (a complete line already in the stash is still returned, since it needs no `read()`).
  - `BUFFER_SIZE` is not a positive value.
  - A memory allocation fails.

**Note:** Because `NULL` is returned in both situations, the return value alone does not tell the end of the file apart from an error.

### Special Cases

#### Last Line Without `\n`

When the file does not end with `\n`, the last line is returned without it. Reading every line with the program from [Usage](#usage):

With `test.txt` containing `first line\nsecond line\nlast line`:

**Output:**
```
first line
second line
last line
```

#### Empty File

When the file is empty, the first call returns `NULL`.

#### Standard Input

`get_next_line()` also reads from `STDIN_FILENO`, including pipes. Each call returns one line, until the end of input (`Ctrl+D` in a terminal).

### Limitations

- **Binary files** — as allowed by the subject, the behavior is undefined. Since the stash is handled as a null-terminated string, a `\0` byte is treated as its end, so the bytes after it in the same chunk are lost.
- **File modified between calls** — as stated in the subject, if the file changes before the end of the file is reached, the behavior is undefined.
- **Switching file descriptors (mandatory part)** — the mandatory part keeps a single stash, so reading from another file descriptor before reaching the end of the current one mixes their data: the bytes left over from the first file descriptor are returned at the start of the line read from the second one. The bonus part removes this limitation.
- **File descriptor range (bonus part)** — only file descriptors from `0` to `127` (`MAX_FD - 1`) are supported. Any other value returns `NULL`.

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
	int		i;

	fd_a = open("a.txt", O_RDONLY);
	fd_b = open("b.txt", O_RDONLY);
	if (fd_a < 0 || fd_b < 0)
		return (1);
	i = 0;
	while (i < 3)
	{
		line = get_next_line(fd_a);
		printf("a: %s", line);
		free(line);
		line = get_next_line(fd_b);
		printf("b: %s", line);
		free(line);
		i++;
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

`get_next_line()` uses a **stash**: a static buffer of `BUFFER_SIZE + 1UL` bytes that holds the bytes already read from the file descriptor but not yet returned. The line itself is built on the heap, by appending the stash to it piece by piece until a `\n` is found or the end of the file is reached.

The work is split among functions with specific responsibilities, so that validating the input, reading, building the line and freeing memory are not concentrated in a single function. As required by the subject, the helper functions are in `get_next_line_utils.c`, so `get_next_line.c` contains only `get_next_line()`, and the utils file holds five functions, the maximum the Norm allows per file:

| Function | File | Responsibility |
| --- | --- | --- |
| `get_next_line()` | `get_next_line.c` | Validates `fd` and `BUFFER_SIZE`, owns the static stash and calls `extract_line()`. |
| `extract_line()` | `get_next_line_utils.c` | Main loop: appends the stash to the line and reads a new chunk, until a `\n`, the end of the file or an error. |
| `append_stash()` | `get_next_line_utils.c` | Moves the stash up to and including the first `\n` (or all of it) to the end of the line, and shifts the rest to the start of the stash. |
| `strjoin_bytes()` | `get_next_line_utils.c` | Allocates a new string with `str` followed by `count` bytes of `bytes`. |
| `fill_stash()` | `get_next_line_utils.c` | Reads up to `BUFFER_SIZE` bytes into the stash and null-terminates them. |
| `cleanup_line()` | `get_next_line_utils.c` | Frees the line and returns `NULL`. |

Only `extract_line()` is declared in the header: the other helpers are `static`, so they are only visible inside `get_next_line_utils.c`.

At each call, `get_next_line()` goes through the following steps:

1. **Validation** — `get_next_line()` returns `NULL` if `fd` is negative or `BUFFER_SIZE` is not positive. Any other invalid `fd` is detected by the first `read()` call, handled in step 3.
2. **Leftover from the previous call** — `extract_line()` starts with an empty line and calls `append_stash()`. If the stash already contains a `\n`, the line is complete and is returned without calling `read()`.
3. **Reading** — otherwise, the stash is now empty, so `fill_stash()` reads a new chunk into it and the loop goes back to step 2.
4. **End of file** — when `read()` returns `0`, the line is returned if it is not empty. If it is empty, there is nothing left to read, so it is freed and `NULL` is returned.

**Example with `BUFFER_SIZE=8` and the file `first line\nsecond line\nlast line`:**
```
Call 1:
  read: "first li"        line: "first li"         stash: ""
  read: "ne\nsecon"       line: "first line\n"     stash: "secon"
  return: "first line\n"

Call 2:
                          line: "secon"            stash: ""
  read: "d line\nl"       line: "second line\n"    stash: "l"
  return: "second line\n"

Call 3:
                          line: "l"                stash: ""
  read: "ast line"        line: "last line"        stash: ""
  read: (end of file)
  return: "last line"

Call 4:
  read: (end of file)     line: ""
  return: NULL
```

#### Why a stash?

- `read()` reads a fixed number of bytes and cannot stop at a `\n`, so a chunk usually contains the end of one line and the beginning of the next. The stash keeps that extra data for the next call.
- Using `lseek()` to go back in the file is forbidden by the subject, and would not work with pipes or standard input anyway.
- As required by the subject, the function reads as little as possible: when the stash already contains a complete line, it is returned without reading any data from the file.

The alternatives would be reading one byte at a time, which needs no stash but makes one `read()` call per character, or reading the whole file at once, which the subject explicitly forbids and which would block on standard input until the end of input. I chose the stash because it reads in chunks and keeps the number of `read()` calls low.

### Static Stash

**Function:** `get_next_line()`.

The stash is declared as `static char stash[BUFFER_SIZE + 1UL];` inside `get_next_line()`. The extra byte holds the `\0` written by `fill_stash()` after the bytes read. A static local variable with no explicit initializer is zero-initialized, so the stash starts as an empty string. This happens only once, before the program starts, and the variable keeps its value after the function returns, but it is still only visible inside the function. It is then passed to `extract_line()` as a pointer, so the helpers work directly on it.

#### Why a static array instead of a pointer?

The stash never holds more than one chunk: every time it is read, its bytes are moved to the line before the next `read()`. Its maximum size is therefore known at compile time (`BUFFER_SIZE` bytes plus the `\0`), so a fixed-size array is enough.

- It needs no `malloc()` and can never fail to be allocated.
- It never has to be freed, so nothing remains allocated between calls, even if the caller stops reading before the end of the file.
- Being static, it is not placed on the stack, so a large `BUFFER_SIZE` does not cause a stack overflow.

### Building the Line

**Functions:** `extract_line()`, `append_stash()` and `strjoin_bytes()`.

`append_stash()` looks for the first `\n` in the stash. The part up to and including it (or the whole stash, if there is none) is appended to the line with `strjoin_bytes()`, which allocates the new string and copies exactly `count` bytes from the stash. The old line is freed and replaced by the new one.

The bytes that remain after the `\n` are then shifted to the beginning of the stash, so the stash always starts with the next unread byte:

```
stash before:  "ne\nsecon"
appended:      "ne\n"
stash after:   "secon"
```

`append_stash()` returns `NEWLINE_FOUND` (`1`) when the line is complete, `0` when more data is needed, or `ALLOC_ERROR` (`-1`) if the allocation fails.

#### Performance

Each append allocates a new line and copies the previous one into it, so a line that spans many chunks is copied many times. With a small `BUFFER_SIZE` and very long lines, this is slower than a larger buffer. I chose to prioritize a simple and small stash, since typical lines are short compared to the cost of the `read()` calls.

### Reading with `BUFFER_SIZE`

**Function:** `fill_stash()`.

`BUFFER_SIZE` is defined at compile time with `-D BUFFER_SIZE=<value>`. The headers define it as `42` inside `#ifndef BUFFER_SIZE`, so this default is only used when the flag is not passed. A value of `0` or less makes `get_next_line()` return `NULL` without reading.

`fill_stash()` reads up to `BUFFER_SIZE` bytes directly into the stash, then writes a `\0` right after the bytes read, so the stash can be handled as a string. Since `read()` only runs when the stash is empty, it can always use the full `BUFFER_SIZE`.

A smaller `BUFFER_SIZE` makes more `read()` calls, while a larger one reserves more static memory. The implementation was tested with values from `1` to `10000000`, on regular files, empty files and standard input.

### Status Codes and Error Handling

**Functions:** `get_next_line()`, `extract_line()`, `append_stash()`, `fill_stash()` and `cleanup_line()`.

The headers define named constants for the values returned by `read()` and by the helpers, to avoid magic numbers:

| Macro | Value | Meaning |
| --- | --- | --- |
| `READ_ERROR` | `-1` | `read()` failed. |
| `ALLOC_ERROR` | `-1` | An allocation in `append_stash()` failed. |
| `NEWLINE_FOUND` | `1` | The line is complete. |
| `END_OF_FILE` | `0` | `read()` reached the end of the file. |

#### Why use these macros?

- They give a name to each value returned by `read()` and by the helpers, so a condition such as `bytes_read == END_OF_FILE` explains itself.
- `READ_ERROR` and `ALLOC_ERROR` are both `-1`, but naming them separately shows which failure each check handles.
- `END_OF_FILE` is not called `EOF`, which `<stdio.h>` already defines as `-1`: reusing that name would clash with any program that includes it.

#### Error Handling

Errors are handled as follows:

- **Invalid `fd`** — a negative `fd` returns `NULL` immediately, before anything is allocated. Any other invalid `fd` (closed, write-only, a directory) makes `read()` fail, which is handled as below.
- **`read()` fails while building the line** — `extract_line()` frees the partial line through `cleanup_line()` and returns `NULL`. Nothing is left behind: `append_stash()` has already moved the stash into the line and emptied it.
- **An allocation fails** — if the first `malloc()` fails, `NULL` is returned directly. If `strjoin_bytes()` fails, the old line is still valid, so `cleanup_line()` frees it and `NULL` is returned.

Since `cleanup_line()` always returns `NULL`, it can be used directly in a `return` statement, such as `return (cleanup_line(line));`.

### Memory Management

**Functions:** `extract_line()`, `append_stash()` and `strjoin_bytes()`.

The only heap memory is the line. It is freed by the function itself on error or at the end of the file, and otherwise returned to the caller, who must free it when it is no longer needed.

### Static Array for Multiple File Descriptors

**Function:** `get_next_line()` (bonus part).

In the bonus part, the stash becomes `static char stash[MAX_FD][BUFFER_SIZE + 1UL];`, a single static variable, as required by the subject. The file descriptor is used as the row index, so each one has its own stash. Static arrays are zero-initialized, so every stash starts as an empty string.

`MAX_FD` is defined as `128` in `get_next_line_bonus.h`. `get_next_line()` rejects any `fd` outside the range `0` to `MAX_FD - 1` before accessing the array, so it never reads or writes outside of it. A failing `read()` only affects the stash of that file descriptor.

This is a fixed implementation limit: the array reserves `MAX_FD * (BUFFER_SIZE + 1UL)` bytes of static memory, so a higher `MAX_FD` also increases the memory reserved for large values of `BUFFER_SIZE`.

The helper functions are the same as in the mandatory part. Only `get_next_line()` changes, to validate the range and select the stash of the given file descriptor.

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

No installation is required.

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

- `-D BUFFER_SIZE=100` — sets the number of bytes read by each call to `read()` (see [Reading with `BUFFER_SIZE`](#reading-with-buffer_size)).
- `-o example` — sets the name of the resulting executable.
- **Bonus part** — include `get_next_line_bonus.h` instead, and compile `get_next_line_bonus.c` and `get_next_line_utils_bonus.c`.
- **Standard input** — running `./example` without arguments reads from standard input until `Ctrl+D`, and `cat test.txt | ./example` reads from a pipe.

## Resources

### Documentation and References

#### Official Documentation

- **Linux Manual Pages** — used to understand the behavior, return values and edge cases of the functions and features related to the project:
  - `man 2 read` — how the `read()` system call works, its return values and the end of file.
  - `man 2 open` — opening files and obtaining file descriptors.
  - `man 2 close` — closing file descriptors.
  - `man 3 malloc` — allocating and freeing memory with `malloc()` and `free()`.
- **42 Documentation** — the project subject was used to check the requirements, allowed functions and the bonus part. The Norm documentation was used as a reference for code style and organization rules.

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
- **File descriptor limits** — how many file descriptors a process can open.
- **Memory release** — when the line must be freed, including when an error occurs partway through.