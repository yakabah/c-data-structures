/**
 * @file deque.h
 * @brief Generic Deque interface.
 */

#ifndef DEQUE_H
#define DEQUE_H

#include "dlist.h"

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief A generic double-ended queue.
 *
 * A doubly linked list is used as the underlying data structure.
 * Elements are copied by value.
 *
 * - The deque owns its allocated storage through the underlying dlist.
 * - Copying the deque structure must not be used to create another owner.
 * - The caller is responsible for managing resources referenced by stored
 *   elements.
 * - The caller must not access the members directly.
 * - The deque does not provide internal synchronization. The caller must
 *   synchronize concurrent accesses when necessary.
 * - Unless otherwise specified, the caller must use an initialized deque.
 * - Non-NULL source and destination pointers passed to element operations
 *   must point to valid objects of the appropriate type and size that are
 *   readable and writable, respectively. These objects must not overlap
 *   the deque structure or its allocated storage.
 * - The element size is fixed until the deque is reinitialized or destroyed.
 */
struct deque {
  struct dlist list;
};

/* Lifecycle */
/**
 * @brief Initializes a deque with the specified element size.
 *
 * @param deque The deque to initialize.
 * @param element_size The size of each element in bytes.
 *
 * @retval 0 Success.
 * @retval -1 If deque is NULL, element_size is zero, or the required node
 *            allocation size would overflow.
 *
 * @pre If deque is non-NULL, it must point to a valid, writable deque object
 *      that does not already own allocated storage.
 *
 * @post On success, the deque is empty and its element size is set to
 *       element_size.
 * @post On failure, the deque is not modified if deque is non-NULL.
 *
 * @note This function does not allocate memory.
 */
int deque_init(struct deque *deque, size_t element_size);

/**
 * @brief Releases all nodes and resets the deque.
 *
 * @post If deque is non-NULL, all members are reset to their zero-initialized
 *       values.
 *
 * @note Passing NULL has no effect.
 * @note A zero-initialized deque is accepted.
 * @note This function may be called repeatedly.
 * @note The deque must be reinitialized before reuse.
 */
void deque_destroy(struct deque *deque);

/* Queries */
/**
 * @brief Returns the number of elements, or zero if deque is NULL.
 */
size_t deque_size(const struct deque *deque);

/**
 * @brief Returns true if deque is NULL or empty.
 */
bool deque_is_empty(const struct deque *deque);

/* Element access */
/**
 * @brief Copies the front element into the output object without removing it.
 *
 * @param deque The deque to access.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If deque is NULL, out is NULL, or the deque is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 * @post The deque remains unchanged.
 */
int deque_front(const struct deque *deque, void *out);

/**
 * @brief Copies the back element into the output object without removing it.
 *
 * @param deque The deque to access.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If deque is NULL, out is NULL, or the deque is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 * @post The deque remains unchanged.
 */
int deque_back(const struct deque *deque, void *out);

/* Modifiers */
/**
 * @brief Inserts a copy of the specified element at the front of the deque.
 *
 * @param deque The deque to modify.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If deque is NULL, value is NULL, the element count would overflow,
 *            or memory allocation fails.
 *
 * @post On success, the deque size is increased by one.
 * @post On failure, the deque remains unchanged.
 */
int deque_push_front(struct deque *deque, const void *value);

/**
 * @brief Inserts a copy of the specified element at the back of the deque.
 *
 * @param deque The deque to modify.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If deque is NULL, value is NULL, the element count would overflow,
 *            or memory allocation fails.
 *
 * @post On success, the deque size is increased by one.
 * @post On failure, the deque remains unchanged.
 */
int deque_push_back(struct deque *deque, const void *value);

/**
 * @brief Removes the front element from the deque.
 *
 * @param deque The deque to modify.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If deque is empty or NULL.
 *
 * @post On success, the deque size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the deque and any non-NULL output object remain unchanged.
 */
int deque_pop_front(struct deque *deque, void *out);

/**
 * @brief Removes the back element from the deque.
 *
 * @param deque The deque to modify.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If deque is empty or NULL.
 *
 * @post On success, the deque size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the deque and any non-NULL output object remain unchanged.
 */
int deque_pop_back(struct deque *deque, void *out);

/**
 * @brief Removes all elements from the deque.
 *
 * @post The deque is empty and retains its element size.
 *
 * @note Passing NULL has no effect.
 * @note The deque can be reused without reinitialization.
 */
void deque_clear(struct deque *deque);

#endif
