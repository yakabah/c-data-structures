/**
 * @file queue.h
 * @brief Generic Queue interface.
 */

#ifndef QUEUE_H
#define QUEUE_H

#include "slist.h"

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief A generic FIFO container.
 *
 * A singly linked list is used as the underlying data structure.
 * Elements are copied by value.
 *
 * - The queue owns its allocated storage through the underlying slist.
 * - Copying the queue structure must not be used to create another owner.
 * - The caller is responsible for managing resources referenced by stored
 *   elements.
 * - The caller must not access the members directly.
 * - The queue does not provide internal synchronization. The caller must
 *   synchronize concurrent accesses when necessary.
 * - Unless otherwise specified, the caller must use an initialized queue.
 * - Non-NULL source and destination pointers passed to element operations
 *   must point to valid objects of the appropriate type and size that are
 *   readable and writable, respectively. These objects must not overlap
 *   the queue structure or its allocated storage.
 * - The element size is fixed until the queue is reinitialized or destroyed.
 */
struct queue {
  struct slist list;
};

/* Lifecycle */
/**
 * @brief Initializes a queue with the specified element size.
 *
 * @param queue The queue to initialize.
 * @param element_size The size of each element in bytes.
 *
 * @retval 0 Success.
 * @retval -1 If queue is NULL, element_size is zero, or the required node
 *            allocation size would overflow.
 *
 * @pre If queue is non-NULL, it must point to a valid, writable queue object
 *      that does not already own allocated storage.
 *
 * @post On failure, the queue is not modified if queue is non-NULL.
 *
 * @note This function does not allocate memory.
 */
int queue_init(struct queue *queue, size_t element_size);

/**
 * @brief Releases all nodes and resets the queue.
 *
 * @pre If queue is non-NULL, it must point to an initialized or previously
 *      destroyed queue.
 *
 * @note Passing NULL has no effect.
 * @note This function may be called repeatedly.
 * @note The queue must be reinitialized before reuse.
 */
void queue_destroy(struct queue *queue);

/* Queries */
/**
 * @brief Returns the number of elements, or zero if queue is NULL.
 */
size_t queue_size(const struct queue *queue);

/**
 * @brief Returns true if queue is NULL or empty.
 */
bool queue_is_empty(const struct queue *queue);

/* Element access */
/**
 * @brief Copies the front element into the output object without removing it.
 *
 * @param queue The queue to access.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If queue is NULL, out is NULL, or the queue is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 * @post The queue remains unchanged.
 */
int queue_peek(const struct queue *queue, void *out);

/* Modifiers */
/**
 * @brief Inserts a copy of the specified element at the back of the queue.
 *
 * @param queue The queue to modify.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If queue is NULL, value is NULL, the element count would overflow,
 *            or memory allocation fails.
 *
 * @post On success, the queue size is increased by one.
 * @post On failure, the queue remains unchanged.
 */
int queue_enqueue(struct queue *queue, const void *value);

/**
 * @brief Removes the front element from the queue.
 *
 * @param queue The queue to modify.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If queue is empty or NULL.
 *
 * @post On success, the queue size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the queue and any non-NULL output object remain unchanged.
 */
int queue_dequeue(struct queue *queue, void *out);

/**
 * @brief Removes all elements from the queue.
 *
 * @post The queue is empty and retains its element size.
 *
 * @note Passing NULL has no effect.
 * @note The queue can be reused without reinitialization.
 */
void queue_clear(struct queue *queue);

#endif
