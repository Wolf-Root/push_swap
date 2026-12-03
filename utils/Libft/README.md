*This project has been created as part of the 42 curriculum by yfarhat.*

# Libft

## Description
Libft is a custom C library built from scratch as part of the 42 curriculum. The objective of this project is to reimplement foundational standard C library functions, along with a collection of string manipulation utilities and linked list data structures.

Writing these functions from scratch provides hands-on mastery over pointer arithmetic, contiguous and dynamic memory allocations on the heap, memory leakage prevention, and low-level data representation in C. The resulting static library (`libft.a`) serves as a reliable toolbox that will be reused across subsequent school assignments.

---

## Instructions

### Compilation
The library is managed via a `Makefile` configured with `-Wall -Wextra -Werror` using `cc`. To compile the library and generate the archive, run:

```bash
make
```

This compiles every source file and creates the static library at the root of the repository:
```text
libft.a
```

### Makefile Rules
* `make` or `make all`: Compiles all source files and packages them into `libft.a`.
* `make clean`: Deletes all intermediate object files (`.o`).
* `make fclean`: Deletes all intermediate object files and the final `libft.a` binary.
* `make re`: Rebuilds the library completely from scratch.

### Using the Library
To use `libft` in your C programs:

1. Include the header file in your source code:
   ```c
   #include "libft.h"
   ```

2. Compile your program and link it with the static archive:
   ```bash
   cc -Wall -Wextra -Werror -g3 -fsanitize=address main.c libft.a -o my_program
   ```
   *(Alternatively: `cc -Wall -Wextra -Werror main.c libft.a -o my_program`)*

---

## Resources

### References & Documentation
* **Linux/UNIX Programmer's Manual**: Primary reference for standard libc specifications (`man 3 strlen`, `man 3 memset`, `man 3 memcpy`, `man 3 memmove`, `man 3 calloc`, `man 3 strdup`).
* **BSD Subsystem (`libbsd`)**: Used to cross-reference BSD implementations of `strlcpy` and `strlcat` with glibc behavior.
* **42 Project Subject**: Used to verify exact function prototypes, memory ownership rules, and constraints.

### AI Usage Declaration
In accordance with the 42 AI directives (Chapter III & Chapter V), AI tools were used during this project strictly for conceptual guidance and verification:
* **Makefile Execution Graph**: Used AI to trace internal GNU Make mechanics—specifically how timestamps trigger rebuilds, how pattern rules (`%.o: %.c`) match stems, and ensuring strict compliance against unintended relinking.
* **Memory Ownership & Lifetime Analysis**: Discussed pointer semantics around shallow versus deep copying in `t_list` nodes, distinguishing between freeing the 16-byte node versus the external heap content.
* **Edge-Case Validation**: Reviewed dynamic allocation failure flows, notably preventing leaks in `ft_lstmap` if `ft_lstnew` fails after `f()` allocates memory.
* **Peer Defense Simulation**: Practiced answering technical defense questions regarding pointer dereferencing, boundary checks, and buffer overlaps in `ft_memmove`.

---

## Library Functions

The library is organized into three distinct parts:

### Part 1: Standard Libc Reimplementations

#### Character Classification & Transformation
* `ft_isalpha`: Checks for an alphabetic character (returns 1 if true, 0 if false).
* `ft_isdigit`: Checks for a digit from '0' to '9' (returns 1 if true, 0 if false).
* `ft_isalnum`: Checks for an alphanumeric character (returns 1 if true, 0 if false).
* `ft_isascii`: Checks whether a character fits into the standard ASCII table (0 to 127).
* `ft_isprint`: Checks for any printable character, including space (ASCII 32 to 126).
* `ft_toupper`: Converts a lowercase letter to uppercase.
* `ft_tolower`: Converts an uppercase letter to lowercase.

#### String Operations
* `ft_strlen`: Calculates and returns the length of a string.
* `ft_strlcpy`: Copies up to `size - 1` characters from a string to a destination buffer, guaranteeing null-termination when `size > 0`.
* `ft_strlcat`: Appends a source string to a destination buffer while respecting size boundaries and ensuring null-termination.
* `ft_strchr`: Locates the first occurrence of a character in a string.
* `ft_strrchr`: Locates the last occurrence of a character in a string.
* `ft_strncmp`: Compares two strings up to `n` characters.
* `ft_strnstr`: Finds the first occurrence of a substring in a string, searching up to `len` bytes.

#### Memory Operations
* `ft_memset`: Sets the first `n` bytes of a memory area to a specified byte value.
* `ft_bzero`: Writes zero bytes (`'\0'`) across `n` bytes of a memory block.
* `ft_memcpy`: Copies `n` bytes from a source memory area to a destination area (non-overlapping).
* `ft_memmove`: Copies `n` bytes between memory areas safely, even if source and destination overlap.
* `ft_memchr`: Searches the first `n` bytes of a memory block for a specific byte.
* `ft_memcmp`: Compares two memory blocks byte by byte for `n` bytes.

#### Allocations & Conversions
* `ft_atoi`: Converts a numeric string into its `int` representation.
* `ft_calloc`: Allocates heap memory for an array and initializes all bytes to zero.
* `ft_strdup`: Allocates memory and returns an exact duplicate of a given string.

---

### Part 2: Additional Utility Functions
* `ft_substr`: Allocates and returns a substring from string `s`, starting at index `start` with length up to `len`.
* `ft_strjoin`: Concatenates prefix `s1` and suffix `s2` into a newly allocated string.
* `ft_strtrim`: Allocates and returns a copy of `s1` with all leading and trailing characters found in `set` removed.
* `ft_split`: Splits string `s` using character delimiter `c` into a newly allocated, NULL-terminated array of strings.
* `ft_itoa`: Converts an integer `n` into a newly allocated string, handling signs and boundary limits.
* `ft_strmapi`: Applies function `f` to each character of string `s`, returning a newly allocated string of the results.
* `ft_striteri`: Applies function `f` to each character of string `s` in-place by passing its pointer and index.
* `ft_putchar_fd`: Outputs a single character `c` to a given file descriptor.
* `ft_putstr_fd`: Outputs a string `s` to a given file descriptor.
* `ft_putendl_fd`: Outputs a string `s` followed by a newline to a given file descriptor.
* `ft_putnbr_fd`: Outputs an integer `n` as text to a given file descriptor.

---

### Part 3: Linked List Functions
Functions built around the `t_list` structure:
```c
typedef struct s_list
{
    void            *content;
    struct s_list   *next;
}   t_list;
```

* `ft_lstnew`: Allocates and initializes a new list element with `content` and sets `next` to `NULL`.
* `ft_lstadd_front`: Adds a new element to the front of a list.
* `ft_lstsize`: Counts and returns the total number of elements in a list as an `unsigned int`.
* `ft_lstlast`: Returns a pointer to the final node in a list.
* `ft_lstadd_back`: Appends a new node to the end of a list.
* `ft_lstdelone`: Frees a node's content using a provided `del` function and frees the node itself.
* `ft_lstclear`: Traverses, deletes, and frees an entire list from a given node onward, resetting the head pointer to `NULL`.
* `ft_lstiter`: Iterates through a list and applies function `f` to the content of every node.
* `ft_lstmap`: Creates a new list by applying function `f` to each node's content, freeing all created elements and intermediate content safely if an allocation fails.