/**
 * @file ring_buffer.h
 * @brief Generic ring buffer interface.
 */

#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief A generic fixed-capacity ring buffer.
 *
 * A ring buffer is a FIFO container that stores elements of the same type and
 * fixed size in contiguous memory. Elements are copied by value.
 *
 * - The capacity and element size are fixed for the lifetime of the initialized
 *   ring buffer.
 * - Insertion into a full ring buffer fails without overwriting existing
 *   elements.
 * - The ring buffer owns its allocated storage.
 * - Copying the ring buffer structure must not be used to create another owner.
 * - The caller is responsible for managing resources referenced by stored
 *   elements.
 * - The caller must not access the members directly.
 * - The ring buffer does not provide internal synchronization. The caller must
 *   synchronize concurrent accesses when necessary.
 * - Unless otherwise specified, the caller must use an initialized ring buffer.
 * - Query functions also accept zero-initialized and previously destroyed ring
 *   buffers. These buffers have zero size and capacity and are considered empty
 *   but not full.
 * - Non-NULL source and destination pointers passed to element operations
 *   must point to valid objects of the appropriate type and size that are
 *   readable and writable, respectively. These objects must not overlap
 *   the ring buffer structure or its allocated storage.
 */
struct ring_buffer {
  unsigned char *data;
  size_t capacity;
  size_t size;
  size_t head;
  size_t element_size;
};

/* Lifecycle */
/**
 * @brief Initializes an empty ring buffer with the specified capacity and
 *        element size.
 *
 * @param buffer The ring buffer to initialize.
 * @param capacity The maximum number of elements the ring buffer can hold.
 * @param element_size The size of each element in bytes.
 *
 * @retval 0 Success.
 * @retval -1 If buffer is NULL, capacity is zero, element_size is zero,
 *            the required memory allocation size would overflow, or memory
 *            allocation fails.
 *
 * @pre If buffer is non-NULL, it must point to a valid, writable buffer object
 *      that does not already own allocated storage.
 *
 * @post On failure, the buffer is not modified if buffer is non-NULL.
 */
int ring_buffer_init(struct ring_buffer *buffer, size_t capacity,
                     size_t element_size);

/**
 * @brief Releases the allocated storage and resets all members to zero or NULL.
 *
 * @pre If buffer is non-NULL, it must point to an initialized,
 *      zero-initialized, or previously destroyed buffer.
 *
 * @note Passing NULL has no effect.
 * @note This function may be called repeatedly on the same buffer.
 * @note The ring buffer must be reinitialized before element operations.
 */
void ring_buffer_destroy(struct ring_buffer *buffer);

/* Queries */
/**
 * @brief Returns the number of elements, or zero if buffer is NULL.
 */
size_t ring_buffer_size(const struct ring_buffer *buffer);

/**
 * @brief Returns the capacity in elements, or zero if buffer is NULL.
 */
size_t ring_buffer_capacity(const struct ring_buffer *buffer);

/**
 * @brief Returns true if buffer is NULL or empty.
 */
bool ring_buffer_is_empty(const struct ring_buffer *buffer);

/**
 * @brief Returns true if buffer is full, or false if buffer is NULL.
 */
bool ring_buffer_is_full(const struct ring_buffer *buffer);

/* Modifiers */
/**
 * @brief Inserts the value at the back.
 *
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If buffer is NULL, value is NULL, or buffer is full.
 *
 * @post On failure, the buffer remains unchanged if buffer is non-NULL.
 */
int ring_buffer_push(struct ring_buffer *buffer, const void *value);

/**
 * @brief Removes the front element.
 *
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If buffer is NULL or empty.
 *
 * @post On failure, the ring buffer and any non-NULL output object remain
 *       unchanged.
 */
int ring_buffer_pop(struct ring_buffer *buffer, void *out);

/**
 * @brief Removes all elements while retaining the allocated storage.
 *
 * @post If the ring buffer is initialized, it remains initialized and empty,
 *       retaining its capacity and element size.
 *
 * @note Passing NULL has no effect.
 * @note Zero-initialized and previously destroyed ring buffers are also
 *       accepted and remain unchanged.
 */
void ring_buffer_clear(struct ring_buffer *buffer);

/* Element access */
/**
 * @brief Copies the front element into the output object without removing it.
 *
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If buffer is NULL, out is NULL, or the ring buffer is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int ring_buffer_front(const struct ring_buffer *buffer, void *out);

/**
 * @brief Copies the back element into the output object without removing it.
 *
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If buffer is NULL, out is NULL, or the ring buffer is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int ring_buffer_back(const struct ring_buffer *buffer, void *out);

#endif
