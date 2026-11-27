This project has been created as part of the 42 curriculum by *helemart*

# Get Next Line
## Reading a line from a file descriptor is way too tedious

This project is part of the 42 curriculum and focuses on file descriptor management, memory allocation, static variables and file reading in C.

The objective is to implement a function called get_next_line() that reads a file descriptor and returns one line at a time.

The function must preserve the unread content between successive calls, allowing the program to continue reading exactly where it stopped.

## Description

The goal of this project is to create a function with the following prototype:

`char *get_next_line(int fd);`

The function reads from a file descriptor and returns the next available line.

A line includes the terminating newline character (\n), if one exists. If the end of the file is reached without a final newline, the remaining content is returned as the last line.

When there is nothing left to read, or an error occurs, the function returns NULL.

One of the main challenges is preserving unread data between function calls without using global variables.

### How the algorithm works

The implementation uses a static variable called stash to preserve the content read from the file descriptor but not yet returned.

The algorithm follows these steps:

1. Initialize the reading buffer: Allocate a temporary buffer of BUFFER_SIZE + 1 bytes. The additional byte is reserved for the null terminator.
2. Read the file descriptor: Use read() to read up to BUFFER_SIZE bytes.
3. Store the content: Append the newly read content to the existing stash. This ensures that previously read characters are not lost.
4. Search for a newline: Check whether the accumulated content contains \n.
5. Extract a line: Once a newline is found, or EOF is reached, extract the first complete line.
6. Preserve the remaining content: If additional characters remain after the extracted line, store them in the stash for the next call.
7. Clean up memory: Free temporary buffers and release the stash when there is no more content to preserve or when an error occurs.

The function therefore reads only as much data as necessary to return the next line, rather than loading the entire file into memory.

### Static variable and memory management

The static variable is essential because local variables normally disappear when a function returns.

By declaring the stash as static, its value survives between successive calls to get_next_line().

The stash stores the unread portion of the file, making it possible to return one line at a time without losing data.

Memory management is particularly important in this project. Every dynamically allocated buffer must eventually be freed, including temporary strings created during concatenation and substring extraction.

### Helper functions

The implementation separates several operations into helper functions:

| Function 		|	Purpose |
| :---			| :--- |
| ft_strdup()	| Duplicates a string into newly allocated memory. |
| ft_strjoin()	| Concatenates two strings into a new allocation. |
| ft_substr()	| Extracts a substring starting at a specified position. |
| ft_calloc()	| Allocates memory and initializes it to zero. |
| search()		| Searches for a character in a string and returns its position. |
| check_error()	| Handles invalid arguments and buffer-size errors. |
| free_null()	| Frees allocated pointers and resets them to NULL. |
| read_line()	| Reads data from the file descriptor and appends it to the stash. |
| append_line()	| Extracts the next line and preserves the remaining content. |

## Instructions
### Compilation

The mandatory project consists of three files:

- get_next_line.c
- get_next_line_utils.c
- get_next_line.h

Compile the project using:

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

The BUFFER_SIZE value determines the maximum number of bytes read during each read() call.

The project must also compile without explicitly defining BUFFER_SIZE, in which case the default value specified in the header is used.

For example:

```
cc -Wall -Wextra -Werror \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Execution

Run the executable by providing a file path:

```
./gnl files/multiple_lines.txt
```

The program will display the lines returned by get_next_line() until EOF is reached.

To test standard input:

`./gnl /dev/stdin`

### Testing

The implementation has been tested using Francinette, the 42 testing framework.

The following configurations were tested:

- BUFFER_SIZE = 1
- BUFFER_SIZE = 42
- BUFFER_SIZE = 10000000

The mandatory tests included:

- Invalid file descriptors.
- Empty files.
- Files containing only newline characters.
- Files with one or multiple lines.
- Files ending with and without a newline.
- Consecutive newline characters.
- Alternating lines with and without terminating newlines.
- Very long lines.
- Standard input.
- Read errors and memory leak checks.

#### Francinette results:

The implementation successfully passed the standard Francinette tests, including:

- norminette
- gnlTester
- fsoares personal tests

## Resources

The following resources were useful for understanding the concepts involved in this project:

- 42 Get Next Line subject — Official project requirements.
- Linux read() documentation — Understanding file descriptor reading.
- Linux malloc() documentation — Dynamic memory allocation.
- Linux free() documentation — Memory deallocation.
- Linux open() documentation — Opening files and obtaining file descriptors.
- Static variables in C — Understanding static storage duration.
- Linked lists in C — Understanding linked list structures.

### AI Use

AI tools were used as supplementary learning and development resources throughout this project.

Their assistance included:

- Reviewing the existing implementation and identifying potential memory management and edge-case issues.
- Helping structure and document the README.
- Developing a testing interface and additional test cases.
- Reviewing the code against the subject requirements.

The final implementation, testing and understanding of the code remain the responsibility of the student.

### Libraries Used

The project uses only standard C/POSIX functions permitted by the subject:

| Library		| Functions |
| :---			| :--- |
| <unistd.h>	| read(), write(), close() |
| <stdlib.h>	| malloc(), free() |
| <fcntl.h>		| open() |
| <stdio.h>		| printf() (testing programs only) |

No external libraries or libft functions are used in the submitted implementation.
