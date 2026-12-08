/**
 * @file utils.h
 * @brief Character classification, math, and struct accessor macros.
 *
 * Provides ASCII character predicates and case conversions, numeric absolute
 * value calculation, and struct getter/setter generator macros.
 */

#ifndef UTILS_H
#define UTILS_H

#include "error.h"

// ----------------------------------------------------------------------------
//                    CHARACTER CLASSIFICATION & CONVERSION
// ----------------------------------------------------------------------------
/**
 * @name Character Classification & Conversion
 * @{
 */

/**
 * @brief Check whether a character is an ASCII decimal digit.
 *
 * Evaluates to non-zero if @p c is between `'0'` and `'9'` inclusive, or `0`
 * otherwise.
 *
 * @param c Character or integer value to test.
 * @return Non-zero (`1`) if @p c is a decimal digit, `0` otherwise.
 *
 * @code{.c}
 * if (IS_DIGIT('7')) { ... }
 * @endcode
 */
#define IS_DIGIT(c) ('0' <= (c) && (c) <= '9')

/**
 * @brief Check whether a character is an ASCII lowercase letter.
 *
 * Evaluates to non-zero if @p c is between `'a'` and `'z'` inclusive, or `0`
 * otherwise.
 *
 * @param c Character or integer value to test.
 * @return Non-zero (`1`) if @p c is a lowercase ASCII letter, `0` otherwise.
 *
 * @code{.c}
 * if (IS_LOWERCASE('g')) { ... }
 * @endcode
 */
#define IS_LOWERCASE(c) ('a' <= (c) && (c) <= 'z')

/**
 * @brief Check whether a character is an ASCII uppercase letter.
 *
 * Evaluates to non-zero if @p c is between `'A'` and `'Z'` inclusive, or `0`
 * otherwise.
 *
 * @param c Character or integer value to test.
 * @return Non-zero (`1`) if @p c is an uppercase ASCII letter, `0` otherwise.
 *
 * @code{.c}
 * if (IS_UPPERCASE('G')) { ... }
 * @endcode
 */
#define IS_UPPERCASE(c) ('A' <= (c) && (c) <= 'Z')

/**
 * @brief Check whether a character is an ASCII alphabetic letter.
 *
 * Evaluates to non-zero if @p c is either an ASCII lowercase or uppercase
 * letter, or `0` otherwise.
 *
 * @param c Character or integer value to test.
 * @return Non-zero (`1`) if @p c is an ASCII letter, `0` otherwise.
 *
 * @warning Evaluates @p c multiple times; avoid expressions with side effects.
 *
 * @code{.c}
 * if (IS_LETTER('A')) { ... }
 * @endcode
 */
#define IS_LETTER(c) (IS_LOWERCASE(c) || IS_UPPERCASE(c))

/**
 * @brief Check whether a value represents end-of-file.
 *
 * Evaluates to non-zero if @p c equals `-1`, or `0` otherwise.
 *
 * @param c Character or integer value to test.
 * @return Non-zero (`1`) if @p c == -1, `0` otherwise.
 *
 * @code{.c}
 * int ch = getchar();
 * if (IS_EOF(ch)) { ... }
 * @endcode
 */
#define IS_EOF(c) ((c) == -1)

/**
 * @brief Convert an ASCII uppercase letter to lowercase.
 *
 * Shifts an uppercase ASCII letter @p c to its corresponding lowercase
 * character.
 *
 * @param c Uppercase ASCII character (`'A'`..`'Z'`).
 * @return Lowercase ASCII character corresponding to @p c.
 *
 * @code{.c}
 * char lower = GET_LOWERCASE('M');
 * @endcode
 */
#define GET_LOWERCASE(c) ((c) - 'A' + 'a')

/**
 * @brief Convert an ASCII lowercase letter to uppercase.
 *
 * Shifts a lowercase ASCII letter @p c to its corresponding uppercase
 * character.
 *
 * @param c Lowercase ASCII character (`'a'`..`'z'`).
 * @return Uppercase ASCII character corresponding to @p c.
 *
 * @code{.c}
 * char upper = GET_UPPERCASE('m');
 * @endcode
 */
#define GET_UPPERCASE(c) ((c) - 'a' + 'A')

/** @} */

// ----------------------------------------------------------------------------
//                              NUMERIC UTILITIES
// ----------------------------------------------------------------------------
/**
 * @name Numeric Utilities
 * @{
 */

/**
 * @brief Compute the absolute value of a number.
 *
 * Returns -@p n when @p n is negative, or @p n otherwise.
 *
 * @param n Numeric expression.
 * @return Non-negative magnitude of @p n.
 *
 * @warning Evaluates @p n twice; avoid expressions with side effects.
 *
 * @code{.c}
 * int dist = ABS(-42);
 * @endcode
 */
#define ABS(n) ((n) < 0 ? -(n) : (n))

/** @} */

// ----------------------------------------------------------------------------
//                          STRUCT ACCESSOR GENERATORS
// ----------------------------------------------------------------------------
/**
 * @name Struct Accessor Generators
 * @{
 */

/**
 * @brief Define an inline getter function for a struct field.
 *
 * Generates `<Struct_type>_get_<Val_name>(struct <Struct_type> *s)`, which
 * asserts `s != NULL` and returns `s-><Val_name>`.
 *
 * @param Struct_type Tag name of the target struct without the `struct`
 * keyword.
 * @param Val_type    Type of the struct member.
 * @param Val_name    Name of the struct member.
 *
 * @note In C99, prepend `static` or provide an `extern inline` declaration for
 *       external linkage.
 *
 * @code{.c}
 * struct point { int x; int y; };
 * static GETTER(point, int, x)
 * @endcode
 */
#define GETTER(Struct_type, Val_type, Val_name)                                \
    inline Val_type Struct_type##_get_##Val_name(struct Struct_type *s)        \
    {                                                                          \
        ASSERT(s != NULL,                                                      \
               "Trying to get " #Val_name " from struct " #Struct_type         \
               " but argument is NULL.");                                      \
        return s->Val_name;                                                    \
    }

/**
 * @brief Define an inline setter function for a struct field.
 *
 * Generates `<Struct_type>_set_<Val_name>(struct <Struct_type> *s, Val_type
 * value)`, which asserts `s != NULL` and assigns `value` to `s-><Val_name>`.
 *
 * @param Struct_type Tag name of the target struct without the `struct`
 * keyword.
 * @param Val_type    Type of the struct member.
 * @param Val_name    Name of the struct member.
 *
 * @note In C99, prepend `static` or provide an `extern inline` declaration for
 *       external linkage.
 *
 * @code{.c}
 * struct point { int x; int y; };
 * static SETTER(point, int, x)
 * @endcode
 */
#define SETTER(Struct_type, Val_type, Val_name)                                \
    inline void Struct_type##_set_##Val_name(struct Struct_type *s,            \
                                             Val_type value)                   \
    {                                                                          \
        ASSERT(s != NULL,                                                      \
               "Trying to set " #Val_name " from struct " #Struct_type         \
               " but argument is NULL.");                                      \
        s->Val_name = value;                                                   \
    }

/**
 * @brief Define both inline getter and setter functions for a struct field.
 *
 * Generates `<Struct_type>_get_<Val_name>` and `<Struct_type>_set_<Val_name>`
 * accessors with non-NULL pointer assertions.
 *
 * @param Struct_type Tag name of the target struct without the `struct`
 * keyword.
 * @param Val_type    Type of the struct member.
 * @param Val_name    Name of the struct member.
 *
 * @note In C99, provide `extern inline` declarations for both generated
 *       functions when external linkage is required.
 *
 * @code{.c}
 * struct point { int x; int y; };
 * INTERFACE(point, int, x)
 * @endcode
 */
#define INTERFACE(Struct_type, Val_type, Val_name)                             \
    GETTER(Struct_type, Val_type, Val_name)                                    \
    SETTER(Struct_type, Val_type, Val_name)

/** @} */

#endif // UTILS_H
