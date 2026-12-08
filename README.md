# better_c

## Goal of the Project

`better_c` is a lightweight, header-only C99 macro library designed to bring modern, robust language ergonomics to C projects. Its primary goal is to provide expressive error reporting, location-aware assertions, Rust-inspired typed `Result` error handling, and small utility helpers without requiring `typedef` definitions, heap allocations, or external runtime dependencies.

## Documentation

Full API documentation generated with Doxygen is available at:
https://avenreal.github.io/better_c/

---

## Headers Overview

The library consists of three modular headers located in `src/`:

- [`src/error.h`](src/error.h): Diagnostic severity tags, error codes, `stderr` logging macros (`PRINT_STDERR`, `THROW_INFO`, `THROW_WARNING`), fatal termination macros (`THROW_ERROR`), and assertions (`ASSERT`).
- [`src/result.h`](src/result.h): Type-safe `Result` definitions (`DEFINE_RESULT`, `DEFINE_RESULT_NAMED`), constructors (`RESULT_OK`, `RESULT_ERR`), predicates (`RESULT_IS_OK`, `RESULT_IS_ERR`), and unwrapping macros (`RESULT_UNWRAP`, `RESULT_UNWRAP_OR`, `RESULT_UNWRAP_OR_ELSE`).
- [`src/utils.h`](src/utils.h): ASCII character predicates and case conversions (`IS_DIGIT`, `IS_LETTER`, `GET_LOWERCASE`, `GET_UPPERCASE`), numeric helpers (`ABS`), and struct accessor generators (`GETTER`, `SETTER`, `INTERFACE`).

---

## 1. `src/error.h`

### Macros and Types

- **`enum error_code`**: Standard error codes shared across assertions and Result types:
  - `ERR_NO_ERROR` (`0`) — Successful operation.
  - `ERR_ASSERT_FAILED` — Assertion check failed.
  - `ERR_MEMORY_ERROR` — Memory allocation failed.
  - `ERR_INVALID_ARGUMENT` — Invalid parameter provided.
  - `ERR_RESULT_IS_ERR` — Attempted to unwrap an error Result as OK.
  - `ERR_RESULT_IS_OK` — Attempted to unwrap an OK Result as an error.
  - `ERR_UNKNOWN` — Unspecified or fallback error.
- **Source Location**:
  - `__FILE_NAME__`: Evaluates to `__FILE__` as a fallback when the compiler does not predefine `__FILE_NAME__`.
- **Severity Prefix Tags**:
  - `INFO`: ANSI color prefix string for informational diagnostics.
  - `WARNING`: ANSI color prefix string for warning diagnostics.
  - `ERROR`: ANSI color prefix string for error diagnostics.
- **Diagnostic Printing (`stderr`)**:
  - `PRINT_STDERR_FMT(Type, Fmt, ...)`: Prints the severity tag `Type`, source file, function, line number, and a formatted message to `stderr`.
  - `PRINT_STDERR(Type, Msg)`: Prints the severity tag `Type`, source location, and a plain string `Msg` safely to `stderr`.
  - `THROW_INFO_FMT(Fmt, ...)` / `THROW_INFO(Msg)`: Prints an `INFO`-tagged diagnostic message with source location to `stderr` without terminating.
  - `THROW_WARNING_FMT(Fmt, ...)` / `THROW_WARNING(Msg)`: Prints a `WARNING`-tagged diagnostic message with source location to `stderr` without terminating.
- **Fatal Error Termination**:
  - `THROW_ERROR_FMT(Code, Fmt, ...)`: Prints `ERROR`-tagged diagnostics, exit code, and a formatted message to `stderr`, then exits with `Code`.
  - `THROW_ERROR(Code, Msg)`: Prints `ERROR`-tagged diagnostics, exit code, and a plain string `Msg` to `stderr`, then exits with `Code`.
- **Assertions**:
  - `ASSERT_FMT(Cond, Fmt, ...)`: Evaluates `Cond`; if false (`0`), prints formatted failure diagnostics and terminates with `ERR_ASSERT_FAILED`.
  - `ASSERT(Cond, Msg)`: Evaluates `Cond`; if false (`0`), prints plain failure diagnostics and terminates with `ERR_ASSERT_FAILED`.

### Short Example

```c
#include <stdio.h>
#include "error.h"

static void process_age(int age)
{
    ASSERT(age >= 0, "Age cannot be negative");

    if (age > 120)
    {
        THROW_WARNING_FMT("Unusually high age: %d", age);
    }

    if (age > 150)
    {
        THROW_ERROR_FMT(ERR_INVALID_ARGUMENT, "Unrealistic age: %d", age);
    }

    THROW_INFO("Age validated");
    printf("Age is valid: %d\n", age);
}

int main(void)
{
    process_age(25);
    return 0;
}
```

---

## 2. `src/result.h`

### Macros

- **Type Specifiers**:
  - `RESULT(Name)`: Expands to `struct <Name>_result`.
  - `RESULT_UNION(Name)`: Expands to `union <Name>_result_union`.
- **Type Definition Macros**:
  - `DEFINE_RESULT_UNION(Name, Type)`: Defines `union <Name>_result_union` with members `Type ok` and `const char *err`.
  - `DEFINE_RESULT_NAMED(Type, Name)`: Defines `RESULT_UNION(Name)`, `RESULT(Name)` (`status` + `value`), and `static inline` constructors `<Name>_result_ok` and `<Name>_result_err` for any type (structs, pointers, enums, qualifiers).
  - `DEFINE_RESULT(Type)`: Defines the Result union, struct, and constructors for a single-word type (`int`, `double`, `size_t`) using `Type` as both payload type and identifier.
- **Constructors**:
  - `RESULT_OK(Name, Value)`: Constructs a successful `RESULT(Name)` holding `Value` with status `ERR_NO_ERROR`.
  - `RESULT_ERR(Name, Code, Message)`: Constructs an error `RESULT(Name)` holding `Message` and `Code` (coercing `ERR_NO_ERROR` to `ERR_UNKNOWN`).
- **Predicates**:
  - `RESULT_IS_OK(...)`: Evaluates to `1` if `.status == ERR_NO_ERROR`, `0` otherwise.
  - `RESULT_IS_ERR(...)`: Evaluates to `1` if `.status != ERR_NO_ERROR`, `0` otherwise.
- **Unwrapping**:
  - `RESULT_UNWRAP(Name, Var, Expr)`: Unwraps the `.ok` value of `Expr` into existing variable `Var`, or terminates with `ERR_RESULT_IS_ERR` on error.
  - `RESULT_UNWRAP_OR(Name, Var, Expr, ...)`: Unwraps the `.ok` value of `Expr` into `Var`, or evaluates and assigns the fallback expression on error.
  - `RESULT_UNWRAP_OR_ELSE(Name, Var, Expr, ...)`: Unwraps `Expr` into `Var`; on error, executes the custom handler with `<Var>_result` in scope (must transfer control or recover with `RESULT_OK`, otherwise terminates with `ERR_RESULT_IS_ERR`).

### Short Example

```c
#include <stdio.h>
#include "result.h"

DEFINE_RESULT(int)

static RESULT(int) divide(int a, int b)
{
    if (b == 0)
    {
        return RESULT_ERR(int, ERR_INVALID_ARGUMENT, "Cannot divide by zero");
    }
    return RESULT_OK(int, a / b);
}

int main(void)
{
    /* 1. Unwrapping success */
    int quotient;
    RESULT_UNWRAP(int, quotient, divide(10, 2))
    printf("10 / 2 = %d\n", quotient);

    /* 2. Fallback on error */
    int safe_div;
    RESULT_UNWRAP_OR(int, safe_div, divide(10, 0), -1)
    printf("10 / 0 with fallback = %d\n", safe_div);

    /* 3. Handling error with custom logic */
    int handled;
    RESULT_UNWRAP_OR_ELSE(int, handled, divide(10, 0), {
        printf("Division error caught (%d): %s\n",
               handled_result.status, handled_result.value.err);
        handled_result = RESULT_OK(int, 0); /* recover with 0 */
    })
    printf("Recovered value: %d\n", handled);

    return 0;
}
```

---

## 3. `src/utils.h`

### Macros

- **Character Classification & Conversion**:
  - `IS_DIGIT(c)`: Evaluates to non-zero if `c` is an ASCII digit (`'0'`–`'9'`), `0` otherwise.
  - `IS_LOWERCASE(c)`: Evaluates to non-zero if `c` is an ASCII lowercase letter (`'a'`–`'z'`), `0` otherwise.
  - `IS_UPPERCASE(c)`: Evaluates to non-zero if `c` is an ASCII uppercase letter (`'A'`–`'Z'`), `0` otherwise.
  - `IS_LETTER(c)`: Evaluates to non-zero if `c` is an ASCII lowercase or uppercase letter, `0` otherwise.
  - `IS_EOF(c)`: Evaluates to non-zero if `c == -1`, `0` otherwise.
  - `GET_LOWERCASE(c)`: Converts an ASCII uppercase letter `'A'`–`'Z'` to lowercase.
  - `GET_UPPERCASE(c)`: Converts an ASCII lowercase letter `'a'`–`'z'` to uppercase.
- **Numeric Helpers**:
  - `ABS(n)`: Evaluates to the non-negative magnitude of `n` (`-(n)` if negative, `(n)` otherwise).
- **Struct Accessor Generators**:
  - `GETTER(Struct_type, Val_type, Val_name)`: Defines an inline getter `<Struct_type>_get_<Val_name>(struct <Struct_type> *s)` that asserts `s != NULL` and returns `s-><Val_name>`.
  - `SETTER(Struct_type, Val_type, Val_name)`: Defines an inline setter `<Struct_type>_set_<Val_name>(struct <Struct_type> *s, Val_type value)` that asserts `s != NULL` and assigns `value` to `s-><Val_name>`.
  - `INTERFACE(Struct_type, Val_type, Val_name)`: Defines both the inline getter and setter functions for the struct field.

### Short Example

```c
#include <stdio.h>
#include "utils.h"

struct point
{
    int x;
    int y;
};

static GETTER(point, int, x)
static SETTER(point, int, x)
static GETTER(point, int, y)

int main(void)
{
    char ch = 'a';
    if (IS_LETTER(ch) && IS_LOWERCASE(ch))
    {
        printf("Uppercase: %c\n", GET_UPPERCASE(ch));
    }

    struct point pt = { 0, -5 };
    point_set_x(&pt, ABS(-12));
    printf("Point: (%d, %d)\n", point_get_x(&pt), point_get_y(&pt));

    return 0;
}
```

---

## Building and Testing

The project uses `make` and standard C99 (`gcc` or `clang`):

```sh
make        # builds test binaries
make test   # builds and runs test_error and test_result
make docs   # generates Doxygen documentation in docs/ (for src/ only)
make clean  # removes compiled binaries
```

Separate test suites are located in [tests/test_error.c](tests/test_error.c) and [tests/test_result.c](tests/test_result.c).
