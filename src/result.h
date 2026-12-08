/**
 * @file result.h
 * @brief Typed Result structs, constructors, predicates, and unwrap macros.
 *
 * Provides Rust-inspired `Result` types in C without `typedef`, supporting
 * primitives, enums, structs, unions, pointers, struct pointers, and
 * pointer-to-pointers.
 */

#ifndef BETTER_C_RESULT_H
#define BETTER_C_RESULT_H

#include "error.h"

// ----------------------------------------------------------------------------
//                              RESULT TYPE NAMES
// ----------------------------------------------------------------------------
/**
 * @name Result Type Names
 * @{
 */

/**
 * @brief Expand to the Result struct type name associated with @p Name.
 *
 * Produces the `struct <Name>_result` type name for the specified Result
 * identifier.
 *
 * @param Name Identifier suffix of the defined Result type.
 *
 * @code{.c}
 * static RESULT(int) divide(int a, int b);
 * static RESULT(point_ptr) alloc_point(int x, int y);
 * @endcode
 */
#define RESULT(Name) struct Name##_result

/**
 * @brief Expand to the Result payload union type name associated with @p Name.
 *
 * Produces the `union <Name>_result_union` payload type name for the specified
 * Result identifier.
 *
 * @param Name Identifier suffix of the defined Result type.
 *
 * @code{.c}
 * RESULT_UNION(int) u;
 * @endcode
 */
#define RESULT_UNION(Name) union Name##_result_union

/** @} */

// ----------------------------------------------------------------------------
//                           RESULT TYPE DEFINITIONS
// ----------------------------------------------------------------------------
/**
 * @name Result Type Definitions
 * @{
 */

/**
 * @brief Define the payload union type for a Result holding @p Type or an error
 * message.
 *
 * Generates `union <Name>_result_union` with `.ok` of type @p Type and `.err`
 * of type `const char *`.
 *
 * @param Name Identifier suffix of the Result type.
 * @param Type C object type stored in the `.ok` member.
 *
 * @note Do not place a trailing semicolon after this macro when compiling with
 *       `-Wpedantic`.
 *
 * @code{.c}
 * DEFINE_RESULT_UNION(int, int)
 * @endcode
 */
#define DEFINE_RESULT_UNION(Name, Type)                                        \
    RESULT_UNION(Name)                                                         \
    {                                                                          \
        Type ok;                                                               \
        const char *err;                                                       \
    };

/**
 * @brief Define a Result struct and inline constructors under an explicit name.
 *
 * Generates a Result struct, payload union, and static inline constructor
 * functions for @p Type using @p Name as the identifier.
 *
 * @param Type C object type stored in the `.ok` member.
 * @param Name Valid C identifier used to name `struct <Name>_result` and its
 *             constructor functions.
 *
 * @note Do not place a trailing semicolon after this macro when compiling with
 *       `-Wpedantic`.
 *
 * @code{.c}
 * DEFINE_RESULT_NAMED(enum color, color)
 * DEFINE_RESULT_NAMED(struct point, point)
 * DEFINE_RESULT_NAMED(int *, int_ptr)
 * DEFINE_RESULT_NAMED(struct point *, point_ptr)
 * DEFINE_RESULT_NAMED(int **, int_ptr_ptr)
 * @endcode
 */
#define DEFINE_RESULT_NAMED(Type, Name)                                        \
    DEFINE_RESULT_UNION(Name, Type)                                            \
    RESULT(Name)                                                               \
    {                                                                          \
        enum error_code status;                                                \
        RESULT_UNION(Name) value;                                              \
    };                                                                         \
                                                                               \
    static inline RESULT(Name) Name##_result_ok(Type value)                    \
    {                                                                          \
        RESULT(Name)                                                           \
        res = { .status = ERR_NO_ERROR, .value = { .ok = value } };            \
        return res;                                                            \
    }                                                                          \
                                                                               \
    static inline RESULT(Name)                                                 \
        Name##_result_err(enum error_code code, const char *error_msg)         \
    {                                                                          \
        RESULT(Name)                                                           \
        res = { .status = (code == ERR_NO_ERROR) ? ERR_UNKNOWN : code,         \
                .value = { .err = error_msg } };                               \
        return res;                                                            \
    }

/**
 * @brief Define a Result struct and inline constructors for a single-word type.
 *
 * Generates a Result struct, payload union, and inline constructor functions
 * using @p Type as both payload type and identifier.
 *
 * @param Type Single-identifier C type (e.g. `int`, `double`, `size_t`).
 *
 * @note Do not place a trailing semicolon after this macro when compiling with
 *       `-Wpedantic`.
 *
 * @code{.c}
 * DEFINE_RESULT(int)
 * DEFINE_RESULT(double)
 * @endcode
 */
#define DEFINE_RESULT(Type) DEFINE_RESULT_NAMED(Type, Type)

/** @} */

// ----------------------------------------------------------------------------
//                            RESULT CONSTRUCTORS
// ----------------------------------------------------------------------------
/**
 * @name Result Constructors
 * @{
 */

/**
 * @brief Construct a successful `RESULT(Name)` holding @p Value.
 *
 * Returns a success Result containing @p Value with status @ref ERR_NO_ERROR.
 *
 * @param Name  Result type name passed to @ref DEFINE_RESULT or
 *              @ref DEFINE_RESULT_NAMED.
 * @param Value Success value to store in `.value.ok`. For compound literals
 *              containing commas, use a local variable or wrap the literal in
 *              extra parentheses, e.g. `((struct point){ .x = 1, .y = 2 })`.
 * @return A `RESULT(Name)` value with `.status == ERR_NO_ERROR`.
 *
 * @code{.c}
 * return RESULT_OK(int, a / b);
 * @endcode
 */
#define RESULT_OK(Name, Value) Name##_result_ok(Value)

/**
 * @brief Construct an error `RESULT(Name)` with an error code and message.
 *
 * Returns an error Result containing @p Message and @p Code, coercing @ref
 * ERR_NO_ERROR to @ref ERR_UNKNOWN.
 *
 * @param Name    Result type name passed to @ref DEFINE_RESULT or
 *                @ref DEFINE_RESULT_NAMED.
 * @param Code    Error code (@ref error_code).
 * @param Message Error description string (`const char *`, may be `NULL`).
 * @return A `RESULT(Name)` value with `.status != ERR_NO_ERROR`.
 *
 * @code{.c}
 * return RESULT_ERR(int, ERR_INVALID_ARGUMENT, "Division by zero");
 * @endcode
 */
#define RESULT_ERR(Name, Code, Message) Name##_result_err((Code), (Message))

/** @} */

// ----------------------------------------------------------------------------
//                             RESULT PREDICATES
// ----------------------------------------------------------------------------
/**
 * @name Result Predicates
 * @{
 */

/**
 * @brief Check whether a Result value represents success.
 *
 * Evaluates to non-zero if the Result status is @ref ERR_NO_ERROR, or zero
 * otherwise.
 *
 * @param ... Expression evaluating to a `RESULT(...)` value.
 * @return Non-zero (`1`) if `.status == ERR_NO_ERROR`, `0` otherwise.
 *
 * @code{.c}
 * if (RESULT_IS_OK(res)) { ... }
 * @endcode
 */
#define RESULT_IS_OK(...) ((__VA_ARGS__).status == ERR_NO_ERROR)

/**
 * @brief Check whether a Result value represents an error.
 *
 * Evaluates to non-zero if the Result status indicates an error, or zero
 * otherwise.
 *
 * @param ... Expression evaluating to a `RESULT(...)` value.
 * @return Non-zero (`1`) if `.status != ERR_NO_ERROR`, `0` otherwise.
 *
 * @code{.c}
 * if (RESULT_IS_ERR(res)) { ... }
 * @endcode
 */
#define RESULT_IS_ERR(...) ((__VA_ARGS__).status != ERR_NO_ERROR)

/** @} */

// ----------------------------------------------------------------------------
//                             RESULT UNWRAPPING
// ----------------------------------------------------------------------------
/**
 * @name Result Unwrapping
 * @{
 */

/**
 * @brief Unwrap a Result into @p Var, running a custom handler on error.
 *
 * Unwraps the success value of @p Expr into @p Var, executing a custom error
 * handler on failure and terminating with @ref ERR_RESULT_IS_ERR if recovery
 * fails.
 *
 * @param Name Identifier suffix of the defined Result type.
 * @param Var  Name of an existing variable to receive the unwrapped value.
 * @param Expr Expression returning `RESULT(Name)`.
 * @param ...  Error-handling statement or block executed when @p Expr fails.
 *
 * @warning Expands to multiple statements; enclose in `{ ... }` inside
 *          unbraced `if`/`else`/`for`/`while` bodies, and omit a trailing `;`.
 *
 * @code{.c}
 * struct point *p;
 * RESULT_UNWRAP_OR_ELSE(point_ptr, p, alloc_point(1, 2),
 * {
 *     fprintf(stderr, "Error (%d): %s\n", (int)p_result.status,
 *             p_result.value.err);
 *     return 1;
 * })
 * @endcode
 */
#define RESULT_UNWRAP_OR_ELSE(Name, Var, Expr, ...)                            \
    RESULT(Name) Var##_result = (Expr);                                        \
    if (RESULT_IS_ERR(Var##_result))                                           \
    {                                                                          \
        __VA_ARGS__                                                            \
    }                                                                          \
    if (RESULT_IS_ERR(Var##_result))                                           \
    {                                                                          \
        THROW_ERROR_FMT(                                                       \
            ERR_RESULT_IS_ERR,                                                 \
            "" #Var "_result is still an error type but should not be. " #Var  \
            " error message: %s",                                              \
            Var##_result.value.err);                                           \
    }                                                                          \
    Var = Var##_result.value.ok;

/**
 * @brief Unwrap a Result into @p Var, or use a fallback expression on error.
 *
 * Assigns the success value of @p Expr to @p Var, or evaluates a fallback
 * expression if @p Expr produces an error.
 *
 * @param Name Identifier suffix of the defined Result type.
 * @param Var  Name of an existing variable to receive the unwrapped value.
 * @param Expr Expression returning `RESULT(Name)`.
 * @param ...  Fallback expression evaluated only if @p Expr returns an error.
 *
 * @warning Expands to multiple statements; enclose in `{ ... }` inside
 *          unbraced `if`/`else`/`for`/`while` bodies, and omit a trailing `;`.
 *
 * @code{.c}
 * struct point pt;
 * RESULT_UNWRAP_OR(point, pt, make_point_err(),
 *                  ((struct point){ .x = 0, .y = 0 }))
 * @endcode
 */
#define RESULT_UNWRAP_OR(Name, Var, Expr, ...)                                 \
    RESULT(Name) Var##_result = (Expr);                                        \
    Var = RESULT_IS_OK(Var##_result) ? Var##_result.value.ok : (__VA_ARGS__);

/**
 * @brief Unwrap a Result into @p Var, terminating the process on error.
 *
 * Unwraps the success value of @p Expr into @p Var, or terminates the process
 * with @ref ERR_RESULT_IS_ERR if @p Expr returns an error.
 *
 * @param Name Identifier suffix of the defined Result type.
 * @param Var  Name of an existing variable to receive the unwrapped value.
 * @param Expr Expression returning `RESULT(Name)`.
 *
 * @warning Expands to multiple statements; enclose in `{ ... }` inside
 *          unbraced `if`/`else`/`for`/`while` bodies, and omit a trailing `;`.
 *
 * @code{.c}
 * struct point pt;
 * RESULT_UNWRAP(point, pt, make_point(3, 4))
 * @endcode
 */
#define RESULT_UNWRAP(Name, Var, Expr)                                         \
    RESULT_UNWRAP_OR_ELSE(                                                     \
        Name, Var, Expr,                                                       \
        THROW_ERROR_FMT(ERR_RESULT_IS_ERR,                                     \
                        "Tried to get result value but " #Expr                 \
                        " returned an error with message: %s",                 \
                        Var##_result.value.err);)

/** @} */

#endif /* !BETTER_C_RESULT_H */
