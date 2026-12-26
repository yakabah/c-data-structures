/**
 * @file stack.h
 * @brief Generic Stack interface.
 */

#ifndef STACK_H
#define STACK_H

#include "vector.h"

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief A generic LIFO container.
 *
 * A vector is used as the underlying data structure.
 * Elements are copied by value.
 *
 * - The stack owns its allocated storage through the underlying vector.
 * - Copying the stack structure must not be used to create another owner.
 * - The caller is responsible for managing resources referenced by stored
 *   elements.
 * - The caller must not access the members directly.
 * - The stack does not provide internal synchronization. The caller must
 *   synchronize concurrent accesses when necessary.
 * - Unless otherwise specified, the caller must use an initialized stack.
 * - Non-NULL source and destination pointers passed to element operations
 *   must point to valid objects of the appropriate type and size that are
 *   readable and writable, respectively. These objects must not overlap
 *   the stack structure or its allocated storage.
 * - Only types with fundamental alignment requirements are supported.
 * - The element size is fixed until the stack is reinitialized or destroyed.
 */
struct stack {
  struct vector vec;
};

/* Lifecycle */
/**
 * @brief Initializes a stack with the specified element size.
 *
 * @param stack The stack to initialize.
 * @param element_size The size of each element in bytes.
 *
 * @retval 0 Success.
 * @retval -1 If stack is NULL or element_size is zero.
 *
 * @pre If stack is non-NULL, it must point to a valid, writable stack object
 *      that does not already own allocated storage.
 *
 * @post On failure, the stack is not modified if stack is non-NULL.
 *
 * @note This function does not allocate memory.
 */
int stack_init(struct stack *stack, size_t element_size);

/**
 * @brief Releases the allocated storage and resets all members to zero or NULL.
 *
 * @pre If stack is non-NULL, it must point to an initialized, zero-initialized,
 *      or previously destroyed stack.
 *
 * @note Passing NULL has no effect.
 * @note This function may be called repeatedly on the same stack.
 * @note The stack must be reinitialized before pushing, popping, or accessing
 *       elements.
 */
void stack_destroy(struct stack *stack);

/* Queries */
/**
 * @brief Returns the number of elements, or zero if stack is NULL.
 *
 * @note Zero-initialized and previously destroyed stacks are also accepted.
 */
size_t stack_size(const struct stack *stack);

/**
 * @brief Returns true if stack is NULL or empty.
 *
 * @note Zero-initialized and previously destroyed stacks are also accepted.
 */
bool stack_is_empty(const struct stack *stack);

/* Element access */
/**
 * @brief Copies the top element into the output object without removing it.
 *
 * @retval 0 Success.
 * @retval -1 stack is NULL, out is NULL, or the stack is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int stack_peek(const struct stack *stack, void *out);

/* Modifiers */
/**
 * @brief Pushes a copy of the supplied value onto the stack.
 *
 * @retval 0 Success.
 * @retval -1 stack is NULL, value is NULL, the maximum representable number of
 *            elements has been reached, or memory allocation fails.
 *
 * @post On failure, the stack remains unchanged if stack is non-NULL.
 *
 * @note The stack grows automatically when necessary.
 */
int stack_push(struct stack *stack, const void *value);

/**
 * @brief Copies the top element into the output object and removes it.
 *
 * @retval 0 Success.
 * @retval -1 stack is NULL, out is NULL, or the stack is empty.
 *
 * @post On failure, the stack remains unchanged if stack is non-NULL, and the
 *       output object remains unchanged if out is non-NULL.
 */
int stack_pop(struct stack *stack, void *out);

/**
 * @brief Removes all elements from the stack.
 *
 * @post If the stack is initialized, it remains initialized and empty,
 *       retaining its allocated storage and element size.
 *
 * @note Passing NULL has no effect.
 * @note Zero-initialized and previously destroyed stacks are also accepted.
 */
void stack_clear(struct stack *stack);

#endif
