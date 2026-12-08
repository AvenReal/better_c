/**
 * @file error.h
 * @brief Error codes and fatal error-reporting macros.
 *
 * Provides @ref error_code along with @ref THROW_ERROR,
 * @ref THROW_ERROR_FMT, @ref ASSERT, and @ref ASSERT_FMT for terminating
 * the process with file, function, line, and error-code diagnostics.
 */

#ifndef BETTER_C_ERROR_H
#define BETTER_C_ERROR_H

#include <err.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef __FILE_NAME__
/**
 * @brief Fallback basename macro when the compiler does not predefine
 *        `__FILE_NAME__`.
 *
 * Evaluates to `__FILE__` as a fallback when `__FILE_NAME__` is unavailable.
 */
#    define __FILE_NAME__ __FILE__
#endif /* !__FILE_NAME__ */

// ----------------------------------------------------------------------------
//                                ERROR CODES
// ----------------------------------------------------------------------------

/**
 * @brief Application error codes shared by @ref THROW_ERROR and Result types.
 */
enum error_code
{
    ERR_NO_ERROR = 0, /**< Operation succeeded (no error). */
    ERR_ASSERT_FAILED, /**< Assert failure. */
    ERR_MEMORY_ERROR, /**< Memory allocation failure. */
    ERR_INVALID_ARGUMENT, /**< Invalid argument passed to a function. */
    ERR_RESULT_IS_ERR, /**< Attempted to unwrap ok of an error Result. */
    ERR_RESULT_IS_OK, /**< Attempted to unwrap error of an ok Result. */
    ERR_UNKNOWN, /**< Unspecified or fallback error code. */
};

// ----------------------------------------------------------------------------
//                           SEVERITY LEVEL PREFIXES
// ----------------------------------------------------------------------------
/**
 * @name Severity Level Prefixes
 * @{
 */

/**
 * @brief ANSI color prefix tag for informational messages.
 *
 * Defines the formatted ANSI prefix string for informational diagnostics.
 */
#define INFO "\x1B[97m[\x1B[37mINFO\x1B[97m] "

/**
 * @brief ANSI color prefix tag for warning messages.
 *
 * Defines the formatted ANSI prefix string for warning diagnostics.
 */
#define WARNING "\x1B[97m[\x1B[33mWARINING\x1B[97m] "

/**
 * @brief ANSI color prefix tag for error messages.
 *
 * Defines the formatted ANSI prefix string for error diagnostics.
 */
#define ERROR "\x1B[97m[\x1B[31mERROR\x1B[97m] "

/** @} */

// ----------------------------------------------------------------------------
//                      LOGGING & FATAL ERROR REPORTING
// ----------------------------------------------------------------------------
/**
 * @name Logging & Fatal Error Reporting
 * @{
 */

/**
 * @brief Print a formatted diagnostic message to `stderr` with source location.
 *
 * Prints the message severity tag, source location diagnostics, and formatted
 * message to `stderr`.
 *
 * @param Type Severity tag string prefix (e.g. @ref INFO, @ref WARNING, @ref
 * ERROR).
 * @param Fmt  `printf`-style format string.
 * @param ...  Format arguments matching @p Fmt.
 *
 * @code{.c}
 * PRINT_STDERR_FMT(INFO, "Invalid value: %d\n", val);
 * @endcode
 */
#define PRINT_STDERR_FMT(Type, Fmt, ...)                                       \
    fprintf(stderr, Type "`%s` -> %s:%d : " Fmt "\n", __FILE_NAME__, __func__, \
            __LINE__, __VA_ARGS__)

/**
 * @brief Print a plain diagnostic message to `stderr` with source location.
 *
 * Prints the message severity tag, source location diagnostics, and plain
 * message string to `stderr`.
 *
 * @param Type Severity tag string prefix (e.g. @ref INFO, @ref WARNING, @ref
 * ERROR).
 * @param Msg  Null-terminated message string to print.
 *
 * @code{.c}
 * PRINT_STDERR(INFO, "Something went wrong\n");
 * @endcode
 */
#define PRINT_STDERR(Type, Msg) PRINT_STDERR_FMT(Type, "%s", Msg)

/**
 * @brief Terminate the process with a formatted error message.
 *
 * Prints formatted error diagnostics with source location to `stderr` and
 * terminates the process with @p Code.
 *
 * @param Code Exit status or @ref error_code value passed to `exit()`.
 * @param Fmt  `printf`-style format string literal.
 * @param ...  Format arguments matching @p Fmt.
 *
 * @warning Expands to multiple statements; enclose in `{ ... }` inside
 *          unbraced `if`/`else`/`for`/`while` bodies.
 *
 * @code{.c}
 * THROW_ERROR_FMT(ERR_INVALID_ARGUMENT, "Invalid index: %zu", idx);
 * @endcode
 */
#define THROW_ERROR_FMT(Code, Fmt, ...)                                        \
    PRINT_STDERR_FMT(ERROR, "Exited with error code %d:\n\t" Fmt "\n", (Code), \
                     __VA_ARGS__);                                             \
    exit((Code))

/**
 * @brief Terminate the process with a plain error message string.
 *
 * Prints error diagnostics with source location to `stderr` and terminates the
 * process with @p Code.
 *
 * @param Code Exit status or @ref error_code value passed to `exit()`.
 * @param Msg  Null-terminated error message string.
 *
 * @warning Expands to multiple statements; enclose in `{ ... }` inside
 *          unbraced `if`/`else`/`for`/`while` bodies.
 *
 * @code{.c}
 * THROW_ERROR(ERR_MEMORY_ERROR, "Out of memory");
 * @endcode
 */
#define THROW_ERROR(Code, Msg) THROW_ERROR_FMT(Code, "%s", Msg)

/**
 * @brief Print a formatted warning message to `stderr` with source location.
 *
 * Prints a warning severity tag, source location diagnostics, and formatted
 * message to `stderr`.
 *
 * @param Fmt `printf`-style format string literal.
 * @param ... Format arguments matching @p Fmt.
 *
 * @code{.c}
 * THROW_WARNING_FMT("Deprecated usage: %s\n", name);
 * @endcode
 */
#define THROW_WARNING_FMT(Fmt, ...) PRINT_STDERR_FMT(WARNING, Fmt, __VA_ARGS__)

/**
 * @brief Print a plain warning message to `stderr` with source location.
 *
 * Prints a warning severity tag, source location diagnostics, and plain message
 * string to `stderr`.
 *
 * @param Msg Null-terminated warning message string.
 *
 * @code{.c}
 * THROW_WARNING("Resource running low\n");
 * @endcode
 */
#define THROW_WARNING(Msg) THROW_WARNING_FMT("%s", Msg)

/**
 * @brief Print a formatted informational message to `stderr` with source
 * location.
 *
 * Prints an informational severity tag, source location diagnostics, and
 * formatted message to `stderr`.
 *
 * @param Fmt Format string or specifier.
 * @param ... Format arguments.
 *
 * @code{.c}
 * THROW_INFO_FMT("%s\n", "Processing started");
 * @endcode
 */
#define THROW_INFO_FMT(Fmt, ...) PRINT_STDERR_FMT(INFO, Fmt, __VA_ARGS__)

/**
 * @brief Print a plain informational message to `stderr` with source location.
 *
 * Prints an informational severity tag, source location diagnostics, and plain
 * message string to `stderr`.
 *
 * @param Msg Null-terminated informational message string.
 *
 * @code{.c}
 * THROW_INFO("Operation succeeded\n");
 * @endcode
 */
#define THROW_INFO(Msg) THROW_INFO_FMT("%s", Msg)

/** @} */

// ----------------------------------------------------------------------------
//                              RUNTIME ASSERTIONS
// ----------------------------------------------------------------------------
/**
 * @name Runtime Assertions
 * @{
 */

/**
 * @brief Assert that a condition is true, terminating with formatted
 * diagnostics if false.
 *
 * Evaluates @p Cond and, if false, prints diagnostics to `stderr` and
 * terminates the process with @ref ERR_ASSERT_FAILED.
 *
 * @param Cond Expression evaluating to a boolean condition.
 * @param Fmt  `printf`-style format string literal describing the assertion
 * failure.
 * @param ...  Arguments corresponding to format specifiers in @p Fmt.
 *
 * @warning Expands to an `if` statement without `do { ... } while (0)`.
 *          Enclose in `{ ... }` inside unbraced `if` branches followed by
 *          an `else` to prevent dangling `else` ambiguities.
 *
 * @code{.c}
 * ASSERT_FMT(ptr != NULL, "Pointer %s was NULL", "ptr");
 * @endcode
 */
#define ASSERT_FMT(Cond, Fmt, ...)                                             \
    if (!(Cond))                                                               \
    {                                                                          \
        THROW_ERROR_FMT(ERR_ASSERT_FAILED,                                     \
                        "Assertion: (" #Cond ") failed: " Fmt, __VA_ARGS__);   \
    }

/**
 * @brief Assert that a condition is true, terminating with a message string if
 * false.
 *
 * Evaluates @p Cond and, if false, prints diagnostics and @p Msg to `stderr`
 * before terminating the process with @ref ERR_ASSERT_FAILED.
 *
 * @param Cond Expression evaluating to a boolean condition.
 * @param Msg  Null-terminated error message string describing the failure.
 *
 * @warning Expands to an `if` statement without `do { ... } while (0)`.
 *          Enclose in `{ ... }` inside unbraced `if` branches followed by
 *          an `else` to prevent dangling `else` ambiguities.
 *
 * @code{.c}
 * ASSERT(len > 0, "Length must be strictly positive");
 * @endcode
 */
#define ASSERT(Cond, Msg) ASSERT_FMT(Cond, "%s", Msg)

/** @} */

#endif /* !BETTER_C_ERROR_H */
