*This project has been created as part of the 42 curriculum by mmirdama.*

# get_next_line

## Description
`get_next_line` is a function that:
- Reads from a file descriptor (`fd`) until it encounters a newline (`\n`) or end-of-file.
- Returns the line (including the newline character, if present).
- Continues reading subsequent lines with each successive call.

**Goal**: The project's success depends on understanding of static variables, file I/O operations, dynamic memory management, and buffer handling. The function must work efficiently regardless of the `BUFFER_SIZE` and handle multiple edge cases such as files without trailing newlines, very long lines, and reading from standard input.

**Overview**: The implementation uses a node registry system to manage per-file-descriptor state. A static linked list tracks multiple file descriptors simultaneously (bonus), with each node storing the file descriptor number and its associated stash (leftover data from previous reads). The algorithm reads data in chunks of `BUFFER_SIZE`, concatenates it to the stash until a newline is found, extracts one line, and preserves any remaining data for the next call.

## Instructions

Macro for `BUFFER_SIZE` is set to value 42. Function works with this value if no `BUFFER_SIZE` is defined at compile time.

To compile the mandatory part:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c
```

The `BUFFER_SIZE` can be set to any positive integer value. For testing purposes, it's recommended to try different values:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c     # Minimal buffer
cc -Wall -Wextra -Werror -D BUFFER_SIZE=9999999 get_next_line.c get_next_line_utils.c  # Large buffer
```

To compile bonus part (handling multiple file descriptors):
```bash
cc -Wall -Wextra -Werror get_next_line_bonus.c get_next_line_utils_bonus.c
```

### Execution

Example usage with a test file:
```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;
    
    fd = open("test.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);  // Don't forget to free!
    }
    close(fd);
    return (0);
}
```

**Important**: The caller must free the returned string after each call to avoid memory leaks.

## Algorithm Explanation

### Selected Approach: Node Registry with String Concatenation

The implementation uses a **linked list registry** to manage multiple file descriptors, where each node stores a file descriptor and its associated stash of unprocessed data.

#### Architecture
```c
typedef struct s_fdnode
{
    int             fd;         // File descriptor number
    char            *stash;     // Leftover data from previous reads
    struct s_fdnode *next;      // Pointer to next node in registry
}   t_fdnode;
```

#### Why This Algorithm?

**1. Multiple File Descriptor Support (Bonus)**
- The registry allows simultaneous reading from multiple file descriptors
- Each file descriptor maintains its own independent state
- Nodes are created on-demand when a new file descriptor is encountered
- Nodes are automatically cleaned up when reading is complete or errors occur

**2. Simple State Management**
- Each node's `stash` holds all unprocessed data for that file descriptor
- Static registry pointer persists between function calls
- Clear separation between node management and line extraction logic

**3. Flexible Memory Usage**
- Memory is allocated only for active file descriptors
- Stash grows dynamically as data is read
- Nodes are removed from registry when no longer needed, freeing memory immediately

**4. Robust Error Handling**
- All malloc failures are caught and handled
- Failed allocations trigger cleanup of associated resources
- Registry nodes are removed on errors to prevent memory leaks
- Function never leaves dangling pointers or orphaned memory

#### Workflow

The algorithm operates in four distinct phases:

1. **Node Retrieval**:
   - Search registry for node matching the file descriptor
   - If not found, create new node with `fd` and `stash = NULL`
   - Insert new node at head of registry for O(1) insertion
   - Return pointer to node (or NULL on allocation failure)

2. **Read**:
   - Allocate temporary buffer of size `BUFFER_SIZE`
   - Check if stash already contains a newline; if yes, skip reading
   - Read `BUFFER_SIZE` bytes from file descriptor into buffer
   - Concatenate buffer to stash using `ft_free_join`
   - Repeat until newline found or EOF/error encountered
   - Handle malloc failures by breaking loop and returning NULL

3. **Extract**:
   - Calculate line length (up to and including `\n` if present)
   - Allocate exact space needed for line plus null terminator
   - Copy characters from stash into line
   - Return extracted line (or NULL if stash is empty or malloc fails)

4. **Update and Clean**:
   - Find position of `\n` in stash
   - If characters exist after `\n`, create new stash containing only those characters
   - If no characters after `\n` or at EOF, set stash to NULL
   - Free old stash memory
   - If stash becomes NULL or errors occur, remove node from registry

#### Key Helper Functions

- **`ft_free_join`**: Concatenates buffer to stash, frees old stash, returns new concatenated string. 
- **`get_fd_node`**: Searches registry for matching fd, creates new node if needed
- **`remove_node`**: Removes node from registry, frees stash and node memory
- **`extract_line`**: Creates new string containing one line from stash
- **`update_stash`**: Creates new stash with leftover data after extracted line

#### Performance Considerations

**Time Complexity**: 
- For a line of length N with BUFFER_SIZE B: O(N²/B) due to repeated string concatenation
- Each concatenation copies all previously read data
- Performance degrades with very small buffer sizes on very long lines

**Trade-offs**:
- Simple implementation and clear code structure
- Acceptable performance for typical use cases (BUFFER_SIZE ≥ 42, reasonable line lengths)
- May timeout on stress tests with very small buffers (e.g., BUFFER_SIZE=10) and extremely long lines (20000+ characters)
- Alternative approaches (linked list of buffers) would have O(N) time complexity but greater code complexity

## Bonus Features

The bonus implementation is identical to the mandatory version and supports:

1. **Multiple File Descriptors**: Can read from multiple files simultaneously by maintaining a registry of active file descriptors
2. **Single Static Variable**: Uses only one static variable (the registry pointer) to manage all file descriptor states

Example with multiple files:
```c
int fd1 = open("file1.txt", O_RDONLY);
int fd2 = open("file2.txt", O_RDONLY);

char *line1 = get_next_line(fd1);  // Read from file1
char *line2 = get_next_line(fd2);  // Read from file2
char *line3 = get_next_line(fd1);  // Continue reading file1

free(line1);
free(line2);
free(line3);
close(fd1);
close(fd2);
```

## Resources

### Documentation
- [Linux Programmer's Manual - read(2)](https://man7.org/linux/man-pages/man2/read.2.html) - Official documentation for the `read()` system call
- [C Programming - Static Variables](https://www.geeksforgeeks.org/static-variables-in-c/) - Understanding static variable lifetime and scope
- [Linked Lists in C](https://www.learn-c.org/en/Linked_lists) - Tutorial on linked list implementation

### Articles and Tutorials
- [get_next_line explained](https://www.youtube.com/watch?v=8E9siq7apUU&t=1172s) - Overview of various algorithm approaches
- [Understanding File Descriptors](https://en.wikipedia.org/wiki/File_descriptor) - Overview of file descriptor concepts
- [Time Complexity](https://en.wikipedia.org/wiki/Time_complexity) - Understanding optimization to manage time it takes for function to operate

### Testing
- [Francinette](https://github.com/xicodomingues/francinette) - Comprehensive testing suite for 42 projects
- Passes all standard tests and nearly all strict tests (timeout only on pathological cases: BUFFER_SIZE=10 with 20000+ character lines)

### AI Usage
1. **Conceptual Understanding**
   - Important concepts for the function (`read()`; file descriptors; memory management)
   - Error handling strategies and edge cases
   - Registry-based approach for multiple file descriptor management
   - Memory leak prevention and proper cleanup

2. **Code Review & Debugging**
   - Compliance with norminette (function number limits; function lines limits)
   - Identifying potential leaks, double-frees, and use-after-free bugs
   - Segfault debugging in strict test conditions
   - Malloc failure handling and infinite loop prevention

3. **Documentation**
   - Generating and refining README
   - Reviewing technical descriptions for accuracy and clarity
   - Explaining algorithm trade-offs and performance characteristics