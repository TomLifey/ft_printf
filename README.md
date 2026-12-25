*This project has been created as part of the 42 curriculum by mabutair.*

# ft_printf

## Description

**ft_printf** is a C library project from the 42 curriculum whose goal is to recode the standard `libc` `printf()` function and build it into a static archive (`libftprintf.a`).

The project introduces variadic functions in C via `<stdarg.h>` (`va_start`, `va_arg`, `va_end`), character-by-character output without internal buffer management, strict error propagation on `write()` failures, and modular codebase organization compliant with the 42 Norm.

### Supported Conversions

`int ft_printf(const char *format, ...);` handles the following mandatory format specifiers:

| Specifier | Behavior |
| :--- | :--- |
| `%c` | Prints a single character (`int` promoted from `char`). |
| `%s` | Prints a null-terminated string (prints `(null)` if the pointer is `NULL`). |
| `%p` | Prints a `void *` pointer address in lowercase hexadecimal prefixed with `0x` (prints `(nil)` on Linux if `NULL`). |
| `%d` | Prints a signed decimal (base 10) integer. |
| `%i` | Prints a signed integer in base 10. |
| `%u` | Prints an unsigned decimal (base 10) integer. |
| `%x` | Prints an unsigned hexadecimal (base 16) number in lowercase (`0-9a-f`). |
| `%X` | Prints an unsigned hexadecimal (base 16) number in uppercase (`0-9A-F`). |
| `%%` | Prints a literal percent sign (`%`). |

---

## Instructions

### Compilation

The repository includes a `Makefile` that compiles all source files with `cc` using `-Wall -Wextra -Werror` and archives them with `ar rcs` into `libftprintf.a` at the root of the repository:

```bash
make        # Compiles libftprintf.a
make clean  # Removes object files (*.o)
make fclean # Removes object files and libftprintf.a
make re     # Rebuilds the library from scratch
```

### Usage & Execution

Include `"ft_printf.h"` in your C source files and link `libftprintf.a` during compilation:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("User: %s | ID: %d | Hex: %x | Ptr: %p\n",
			"mabutair", 42, 255, &len);
	ft_printf("Printed %d characters.\n", len);
	return (0);
}
```

Compile your program with the static library:

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test_printf
./test_printf
```

---

## Algorithm & Data Structure Justification

### Chosen Data Structures

* **No Heap Allocation (`malloc`-free design):** In accordance with the subject rule forbidding internal buffer management, `ft_printf` avoids allocating dynamic buffers or intermediate string representations. Every character is written directly to file descriptor `1` using `write(1, ..., 1)`. This guarantees $O(1)$ auxiliary heap space and eliminates any risk of memory leaks.
* **Variadic Argument List (`va_list`):** Standard C `<stdarg.h>` macros iterate sequentially through unnamed arguments as format specifiers are encountered, ensuring `va_end` is always called before returning.
* **Explicit `long` Promotion & `unsigned long` Casting:**
  * In `ft_putnbr`, the input `int n` is stored in a `long` variable (`num = n`) before negation. This safely handles `INT_MIN` (`-2147483648`) without signed integer overflow.
  * In `ft_putptr`, `void *ptr` is cast to `unsigned long` so full 64-bit memory addresses are converted cleanly without sign-extension issues.

### Chosen Algorithm & File-by-File Architecture

The implementation uses a **single-pass linear parser** paired with **recursive base-conversion helpers**, separated into single-responsibility modules:

1. **`ft_printf.h`:** Declares the public `ft_printf` prototype alongside internal helper prototypes (`ft_putchar`, `ft_putstr`, `ft_putnbr`, `ft_putptr`, `ft_putunsigned`, `ft_puthex`) and includes only `<stdarg.h>`, `<stdlib.h>`, and `<unistd.h>`.
2. **`ft_printf.c`:**
   * `ft_printf`: Validates that `format` is non-`NULL`, initializes `va_list`, delegates parsing to `ft_parse_format`, closes `va_list` via `va_end`, and returns the total printed byte count (or `-1` on error).
   * `ft_parse_format`: Iterates linearly ($O(N)$ over the format string length). Plain characters are written immediately; `%` triggers specifier dispatch via `ft_check_format` (returning `-1` on a trailing lone `%`).
   * `ft_check_format` & `ft_putunknown`: Dispatches each specifier to its dedicated conversion handler, or falls back to printing `%<char>` literally for unrecognized specifiers to match `glibc` behavior.
3. **`ft_putchar.c` (`ft_putchar`):** Atomic output primitive wrapping `write(1, &chr, 1)` and returning `-1` if `write` fails.
4. **`ft_putstr.c` (`ft_putstr`):** Handles `NULL` strings (`"(null)"`) and iterates through characters, propagating `-1` immediately if any `write` call fails.
5. **`ft_putnbr.c` (`ft_putnbr`):** Recursively divides `num` by `10` ($O(\log_{10} n)$ recursion depth, at most 10 frames) to print digits from most significant to least significant without allocating a temporary digit array.
6. **`ft_putunsigned.c` (`ft_putunsigned`):** Applies the same recursive base-10 decomposition to `unsigned int` values up to `UINT_MAX`.
7. **`ft_puthex.c` (`ft_puthex`):** Recursively divides by `16` ($O(\log_{16} n)$ depth, at most 8 frames) and indexes into a passed base string (`"0123456789abcdef"` or `"0123456789ABCDEF"`) to support both `%x` and `%X` with one function.
8. **`ft_putptr_hex.c` (`ft_putptr` & `ft_putptr_hex`):** Checks for `NULL` (`"(nil)"`), writes the `"0x"` prefix, and recursively converts the `unsigned long` address in base 16 (at most 16 frames on 64-bit systems).

**Complexity Summary:**
* **Time Complexity:** $O(N + \sum \log_b(v_i))$, where $N$ is the length of `format` and each numeric argument $v_i$ takes $O(\log_b v_i)$ steps (bounded by at most 16 recursive calls per number).
* **Space Complexity:** $O(1)$ heap space (zero dynamic allocations) and $O(1)$ bounded call-stack space (maximum recursion depth of 16 frames for 64-bit hex addresses).

---

## Resources

### References
* `man 3 printf` & `man 3 stdarg` — Linux Programmer's Manual specifications for format conversions and variadic argument macros.
* *The C Programming Language* (2nd Edition), Brian W. Kernighan & Dennis M. Ritchie — Section 7.3 (Variable-length Argument Lists).
* 42 `ft_printf` Subject (Version 12.1) & 42 Norm (v4) documentation.

### AI Usage
* **Code Review & Automated Edge-Case Auditing:** AI was used to simulate Moulinette and `francinette --strict` test suites against the completed C implementation, identifying edge cases such as `write()` failure propagation (`-1` return handling when `stdout` is closed), unknown specifier fallback (`%z`), `Makefile` case sensitivity on Linux, and Norm v4 formatting/alignment rules.
* **Documentation Structuring:** AI assisted in drafting and formatting this `README.md` to ensure all sections required by Chapter V of the subject were accurately documented against the final source files.