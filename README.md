*This project has been created as part of the 42 curriculum by dmadeira.*

# Get Next Line

## Description

Get Next Line is a C project from the 42 curriculum. Its goal is to implement a function that reads from a file descriptor and returns one line at a time.

The function can be called repeatedly to read an entire file or standard input, returning a newly allocated string containing the next line on each successful call.

The returned line includes the newline character (`\n`) when one is present. If the final line does not end with a newline, it is returned as-is. The function returns `NULL` when there is no more input or when a read or allocation error occurs.

The implementation also supports reading from multiple file descriptors independently, preserving the unread data associated with each one.

## Instructions

### Compilation

The project consists of the following files:

- `get_next_line.c`: Contains the main `get_next_line` function.
- `get_next_line_utils.c`: Contains the helper functions.
- `get_next_line.h`: Contains the function prototypes and buffer configuration.

Compile the source files with:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c
```

The buffer size can be changed at compilation time using the `-D` flag:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c
```

For example, `BUFFER_SIZE` can be set to `1`, `42`, or `9999`. If it is not defined during compilation, the default value specified in the header is used.

The project must also work with the default buffer size, without explicitly defining `BUFFER_SIZE`.

### Usage

Include `get_next_line.h` in your source file and call the function with a valid file descriptor.

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("example.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

The caller is responsible for freeing every line returned by the function.

## Algorithm

The implementation uses a **buffer-and-stash approach** to retrieve one line at a time without reading the entire file into memory beforehand.

### 1. Reading data

The function uses `read()` to retrieve up to `BUFFER_SIZE` bytes from the file descriptor.

Since `read()` does not necessarily return a complete line, the retrieved data must be stored until a newline is found or the end of the input is reached.

### 2. Storing unread data

A stash is used to preserve data that has already been read but does not yet belong to the line being returned.

When a newline is found, the function extracts the line up to and including that newline. Any remaining characters are kept in the stash for the next call.

This avoids discarding data and prevents unnecessary additional reads.

### 3. Handling multiple file descriptors

The function maintains independent state for each file descriptor.

A static variable is used to preserve this state between function calls. Each file descriptor has its own stash, allowing the function to switch between different files without mixing their contents.

This approach was chosen because it provides a straightforward way to maintain persistent state without using global variables.

### 4. Returning the line

Once a complete line is available, the function allocates memory for it, copies the relevant characters, and returns it.

If the end of the input is reached, any remaining characters are returned as the final line. If no characters remain, the function returns `NULL`.

### Why this algorithm?

The buffer-and-stash approach was selected because it satisfies the project's main requirements:

- It reads only the data needed to obtain the next line.
- It avoids loading the entire file into memory.
- It preserves unread data between consecutive calls.
- It supports different buffer sizes.
- It allows multiple file descriptors to be handled independently.

It also provides a clear separation between reading data, storing remaining characters, and extracting the requested line.

## Resources

### Documentation and references

- [W3Schools - C Static Variables](https://www.w3schools.com/c/c_static_variables.php): Used to understand how static variables work in C and how they preserve their values between function calls.

### AI usage

AI tools were used as learning and debugging support throughout the project.

Specifically, they were used to:

- Clarify how static variables preserve state between function calls.
- Understand file descriptors and how `read()` behaves.
- Explore how to manage independent stashes when reading from multiple file descriptors.
- Discuss memory allocation, buffer handling, and possible edge cases.

The implementation itself was developed and reviewed as part of the project. AI was used to support understanding of the concepts and investigate potential problems, rather than as a replacement for the implementation process.