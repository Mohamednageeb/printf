*This project has been created as part of the 42 curriculum by mnageeb.*

# ft_printf

## Description

**ft_printf** is a recreation of the C standard library function `printf()`, built as a static library, `libftprintf.a`.

The goal of the project is to learn how **variadic functions** work in C (functions that take a variable number of arguments, like `printf`), and to write clean, well-structured and extensible code.

`ft_printf` has the same prototype as the original:

```c
int	ft_printf(const char *format, ...);
```

It prints the format string to the standard output, replacing each conversion with the matching argument, and returns the number of characters printed, exactly like the real `printf`.

### Supported conversions

| Conversion | Prints | Example | Output |
|---|---|---|---|
| `%c` | a single character | `ft_printf("%c", 'A')` | `A` |
| `%s` | a string (`(null)` for a NULL pointer) | `ft_printf("%s", "hi")` | `hi` |
| `%p` | a pointer address in hexadecimal (`(nil)` for NULL) | `ft_printf("%p", &x)` | `0x7ffd4d6dd9a8` |
| `%d` | a signed decimal integer | `ft_printf("%d", -42)` | `-42` |
| `%i` | a signed integer in base 10 (same as `%d`) | `ft_printf("%i", 42)` | `42` |
| `%u` | an unsigned decimal integer | `ft_printf("%u", 42)` | `42` |
| `%x` | an unsigned integer in lowercase hexadecimal | `ft_printf("%x", 255)` | `ff` |
| `%X` | an unsigned integer in uppercase hexadecimal | `ft_printf("%X", 255)` | `FF` |
| `%%` | a percent sign | `ft_printf("%%")` | `%` |

As required by the subject, the buffer management of the original `printf()` is **not** reimplemented: every character is written directly with `write()`.

## Instructions

### Requirements

- A C compiler (`cc`) and `make`
- Linux or macOS (outputs are compared with glibc's `printf` on Linux; on macOS, `printf("%p", NULL)` prints `0x0` instead of `(nil)`)

### Compilation

```bash
make          # builds libftprintf.a (mandatory part)
make bonus    # builds libftprintf.a from the bonus files
make clean    # removes the object files
make fclean   # removes the object files and libftprintf.a
make re       # fclean, then make
```

The library is compiled with `cc -Wall -Wextra -Werror`, created with `ar`, and the Makefile does not relink.

### Usage

Include the header in your program and link the library:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Hello %s, you are %d years old!\n", "world", 42);
	ft_printf("That line was %d characters long.\n", len);
	return (0);
}
```

```bash
cc main.c libftprintf.a -o program
./program
```

## Algorithm and data structure

### Overall design

The code is split into three layers, each with a single job:

| Layer | Function(s) | Role |
|---|---|---|
| 1. Walk the format | `ft_printf` | Reads the format string one character at a time. Normal characters are written directly. When it finds `%`, it hands the next character (the conversion letter) to layer 2. It adds up everything printed and returns the total. |
| 2. Dispatch | `ft_convert` | Looks at the conversion letter and calls the matching print function. |
| 3. Print one conversion | `ft_print_char`, `ft_print_str`, `ft_print_ptr`, `ft_print_nbr`, `ft_print_unsigned`, `ft_print_hex` | Each one reads **one** argument with `va_arg` (using the correct type), prints it, and returns how many characters it printed. |
| Shared helper | `ft_print_base` | Prints any unsigned number in any base (10 or 16). It is used by 5 of the 9 conversions. |

The project needs no allocated data structure: there is no `malloc`, so there is nothing to free and no possible memory leak. The only "structure" is the `va_list`, the list of variadic arguments.

### Variadic arguments

- `va_start(ap, format)` places a "bookmark" right after the last named parameter (`format`), on the first extra argument.
- `va_arg(*ap, type)` reads the current argument as `type` and moves the bookmark to the next one.
- `va_end(ap)` closes the list at the end of `ft_printf`.

The `va_list` is passed **by pointer** (`va_list *ap`) to every helper, so all functions move the same bookmark and each argument is read exactly once.

Each conversion reads the type that the caller really passes:

| Conversion | Type read with `va_arg` |
|---|---|
| `%c` | `int` (a `char` is promoted to `int` when passed through `...`) |
| `%s` | `char *` |
| `%p` | `void *` |
| `%d`, `%i` | `int` |
| `%u`, `%x`, `%X` | `unsigned int` |
| `%%` | nothing |

### Printing numbers: `ft_print_base`

```c
int	ft_print_base(unsigned long n, char *digits, unsigned long base)
```

`n % base` gives the **last** digit of a number and `n / base` removes it, so the digits come out from right to left. To print them in the right order, the function is **recursive**: it first prints everything except the last digit (`ft_print_base(n / base, ...)`), then prints the last digit. Each call prints exactly one digit and returns the number of digits printed so far, so the outermost call returns the total.

The digit is taken from a string used as a lookup table: `"0123456789"` for decimal, `"0123456789abcdef"` or `"0123456789ABCDEF"` for hexadecimal. The same function therefore handles `%d`, `%i`, `%u`, `%x`, `%X` and the digits of `%p`.

**Why this choice:** writing the digit logic once avoids duplicated code, makes each conversion only a few lines long, and makes it easy to add a new base (for example octal with `"01234567"` and base 8).

### Special cases handled

- `%d` with `INT_MIN`: the value is read as `int` but stored in a `long` before changing its sign, because `-(-2147483648)` does not fit in an `int`.
- `%u` and `%x` with a negative value, for example `-1`: the same bits are read as an unsigned number (two's complement), so `-1` prints `4294967295` with `%u` and `ffffffff` with `%x`, like the real `printf`.
- `%s` with `NULL` prints `(null)`. `%p` with `NULL` prints `(nil)`.
- `%c` with `0` prints one zero byte and counts it.
- A `%` at the very end of the format string is never followed past the terminating `'\0'`.

### Return value

Every print function returns exactly how many characters it wrote, and `ft_printf` adds them together with the number of normal characters. The total is the same value the real `printf` returns.

## Bonus

The bonus part handles the flags `#`, `+` and space:

- `+`: prints a plus sign before non-negative numbers with `%d` and `%i` (`%+d` with `42` prints `+42`).
- space: prints a space before non-negative numbers with `%d` and `%i` (`% d` with `42` prints ` 42`). If both `+` and space are given, `+` wins.
- `#`: prints `0x` (or `0X` for `%X`) before non-zero numbers with `%x` and `%X` (`%#x` with `255` prints `0xff`; with `0` it prints `0`).

After a `%`, the flags are read into a small structure, `t_flags` (one field per flag), until the conversion letter is reached. The flags are then passed to the print functions for `%d`, `%i`, `%x` and `%X`, which print the sign or prefix before calling `ft_print_base`. The bonus code lives in the `*_bonus.c` and `ft_printf_bonus.h` files and is built with `make bonus`.

## Resources

- `man 3 printf`: the behaviour, conversions and return value of the original function
- `man 3 stdarg`: `va_start`, `va_arg`, `va_copy` and `va_end`
- [musl libc, `vfprintf.c`](https://git.musl-libc.org/cgit/musl/tree/src/stdio/vfprintf.c): a readable real implementation of `printf`
- [cppreference: Variadic functions](https://en.cppreference.com/w/c/variadic)
- [Two's complement (Wikipedia)](https://en.wikipedia.org/wiki/Two%27s_complement): how negative numbers are stored in binary
- [GNU Make manual](https://www.gnu.org/software/make/manual/)
- The 42 Norm (norminette)

### AI usage

AI (Claude) was used as a learning aid during this project:

- to explain concepts: variadic functions, type promotion, recursion, hexadecimal, two's complement, pointers and memory addresses;
- to review my code and point out bugs (wrong `va_arg` types, missing return values, typos), giving hints rather than solutions;
- to explain Makefile behaviour (relinking, the bonus rule);
- to help reformat the code to match the Norm and to draft this README.

All the logic was written by me, tested against the real `printf`, and I can explain every line.
