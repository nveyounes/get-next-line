*This project has been created as part of the 42 curriculum by yfarhat.*

# get_next_line

## Description

The **get_next_line** project is part of the 42 curriculum. Its goal is to create a function that reads a file or input stream line by line, returning one line at a time.

The function reads from a file descriptor and stores the data between successive calls, allowing it to continue reading from where it previously stopped.

The project introduces important concepts in C programming, including:
- File descriptors and the `read()` system call.
- Static variables and persistent data.
- Dynamic memory allocation and memory management.
- Pointers and pointer manipulation.
- Buffer management and string operations.
- Handling multiple file descriptors (bonus part).

## Instructions

### Compilation

Compile the mandatory part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

Compile the bonus part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl
```

You can change `BUFFER_SIZE` to test different read sizes.

### Execution

Run the compiled program:

```bash
./gnl
```

The function can be used with a file descriptor obtained through `open()`:

```c
int fd = open("file.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```

Make sure to include the appropriate headers:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"
```

### Bonus

The bonus part supports reading from multiple file descriptors independently.

Each file descriptor has its own persistent buffer, allowing the function to switch between different files without losing previously read data.

## Technical Choices

### Static Variable

A static pointer is used to preserve the remaining data between function calls.

This is necessary because `get_next_line()` must remember previously read data after returning a line.

### Passing the Address of a Pointer

The address of the static pointer (`&holder`) is passed to helper functions using a `char **` parameter.

This allows helper functions to modify the original pointer itself, for example, when allocating new memory, joining strings, or updating the remaining content.

### Buffer Management

The `read()` system call reads up to `BUFFER_SIZE` bytes at a time.

The implementation stores the data in a holder until a newline is found or EOF is reached.

## Resources

### Documentation and References

- [read() — Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [open() — Linux manual page](https://man7.org/linux/man-pages/man2/open.2.html)
- [malloc() — Linux manual page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Static variables in C](https://en.cppreference.com/w/c/language/static_storage_duration)
- [42 School](https://42.fr/)

### AI Usage

AI tools were used as a learning resource throughout the project.

They were mainly used for:
- Understanding file descriptors, how they work, and how the operating system manages them.
- Understanding pointers, double pointers (`char **`), and static variables.
- Exploring edge cases and testing scenarios.
- Investigating potential integer overflow and buffer management issues, including wrap-around scenarios when `BUFFER_SIZE` is large.
- Understanding compiler errors, memory errors, and debugging output.

AI was used to support learning and problem-solving rather than to replace the implementation process. The code was written, tested, and debugged (excalidraw is the goat) by me. yes me xD.