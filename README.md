# get_next_line

*This project has been created as part of the 42 curriculum by [Your Login/Name].*

## Description

**get_next_line** is a C function that allows you to read a line ending with a newline character from a file descriptor. The primary goal of this project is to learn about **static variables**, file descriptors, and dynamic memory management.

Calling the function in a loop will allow you to read the text available on the file descriptor one line at a time until the end of the text. It functions similarly to standard library functions like `fgets`, but it is robust enough to handle arbitrary buffer sizes and multiple file descriptors simultaneously (Bonus).

## Algorithm and Data Structure

### Mandatory Part: Static Buffer
The core component of the mandatory implementation is a **static character array**:
```c
static char buffer[BUFFER_SIZE + 1];
```
* **Persistence:** Unlike local variables, this static buffer retains its value between function calls. This is crucial because read() might retrieve more characters than needed for the current line. The static buffer stores these "leftover" characters for the next call.

* **Logic:**

	1. **Check Buffer:** The function first checks if the static buffer contains data from a previous call.

	2. **Read Loop:** If no newline is found, it reads from the file descriptor into the buffer and appends it to the current line (read_and_add).

	3. **Update:** Once a line is extracted, update_static shifts the remaining characters to the beginning of the buffer to prepare for the next call.


**Bonus Part: Multiple File Descriptors**

The bonus version addresses the limitation of handling only one file at a time. To achieve this, the data structure was upgraded to a 2D array:

```C
static char buffer[1024][BUFFER_SIZE + 1];
```
* **Mapping:** The File Descriptor (`fd`) integer serves as the index for the first dimension of the array.

* **Isolation:** `buffer[fd]` accesses the specific buffer dedicated to that file. This ensures that reading from `fd 3` does not overwrite the data stored for `fd 4`, allowing the program to alternate between files without losing the reading state.

## Instructions
### Compilation
You must define the `BUFFER_SIZE` macro at compilation time. If not defined, your header should provide a default value.

### Mandatory Compilation:

```Bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
```
### Bonus Compilation:

```Bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o gnl_bonus
```
### Usage
To use the function in your project, include the header `get_next_line.h`.

### Example `main.c`:

```C
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    // Open a file
    fd = open("example.txt", O_RDONLY);
    if (fd == -1)
        return (1);

    // Read loop
    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line); // Important: Always free the line after use!
    }
    
    close(fd);
    return (0);
}
```
### Resources
#### References
* [man read](https://man7.org/linux/man-pages/man2/read.2.html) - Documentation for the system call used to read files.

* [man open](https://man7.org/linux/man-pages/man2/open.2.html) - Documentation for opening file descriptors.

* [Static Variables in C](https://en.wikipedia.org/wiki/Static_variable) - Explanation of variable persistence and scope.

#### AI Usage
* Documentation: AI was used to structure and draft this `README.md` file to ensure clarity and compliance with project submission requirements.

* Debugging: AI assisted in analyzing the execution flow of the `is_line` and `update_static` functions to identify off-by-one errors and ensure the buffer index was correctly shifted.

* Memory Logic: AI was consulted to clarify the logic required for the `add_to_line` function, specifically regarding how to correctly `malloc` and `free` strings when joining buffers to avoid memory leaks.