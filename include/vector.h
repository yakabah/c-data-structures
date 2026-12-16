/**
 * @file vector.h
 * @brief Generic dynamic array interface.
 */

#ifndef VECTOR_H
#define VECTOR_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief A generic dynamically resizable array.
 *
 * A vector stores elements of the same type and fixed size in contiguous
 * memory. Elements are copied by value.
 *
 * - The vector owns its allocated storage.
 * - Copying the vector structure must not be used to create another owner.
 * - The caller is responsible for managing resources referenced by stored
 *   elements.
 * - The caller must not modify the members directly.
 * - Unless otherwise specified, the caller must use an initialized vector.
 * - Non-NULL source and destination pointers passed to element operations must
 *   point to valid objects of the appropriate type and size that are readable
 *   and writable, respectively. These objects must not overlap the vector
 *   structure or its allocated storage.
 * - Only types with fundamental alignment requirements are supported.
 * - The vector does not provide internal synchronization. The caller must
 *   synchronize concurrent accesses when necessary.
 * - The element size is fixed until the vector is reinitialized or destroyed.
 * - Successful reallocation or deallocation of the storage invalidates pointers
 *   to the previous storage.
 */
struct vector {
  void *data;      /**< Pointer to allocated storage. */
  size_t size;     /**< Number of stored elements. */
  size_t capacity; /**< Maximum number of elements that can be stored without
                      growth. */
  size_t element_size; /**< Size of each element in bytes. */
};

/* Lifecycle */
/**
 * @brief Initializes a vector with the specified element size and zero
 *        capacity.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL or element_size is zero.
 *
 * @pre If vec is non-NULL, it must point to a valid, writable vector object
 *      that does not already own allocated storage.
 *
 * @post On failure, the vector is not modified if vec is non-NULL.
 *
 * @note This function does not allocate memory.
 */
int vector_init(struct vector *vec, size_t element_size);

/**
 * @brief Releases the allocated storage and resets all members to zero or NULL.
 *
 * @pre If vec is non-NULL, it must point to an initialized, zero-initialized,
 *      or previously destroyed vector.
 *
 * @note Passing NULL has no effect.
 * @note This function may be called repeatedly on the same vector.
 * @note The vector must be reinitialized before reserving or shrinking storage,
 *       accessing elements, or inserting or removing elements.
 */
void vector_destroy(struct vector *vec);

/* Queries */
/**
 * @brief Returns the number of elements, or zero if vec is NULL.
 *
 * @note Zero-initialized and previously destroyed vectors are also accepted.
 */
size_t vector_size(const struct vector *vec);

/**
 * @brief Returns the current capacity in elements, or zero if vec is NULL.
 *
 * @note Zero-initialized and previously destroyed vectors are also accepted.
 */
size_t vector_capacity(const struct vector *vec);

/**
 * @brief Returns true if the vector is empty or vec is NULL.
 *
 * @note Zero-initialized and previously destroyed vectors are also accepted.
 */
bool vector_is_empty(const struct vector *vec);

/* Capacity management */
/**
 * @brief Reserves storage for at least the specified number of elements.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL, the element size is zero, the requested storage size
 *         would overflow, or memory allocation fails.
 *
 * @post On failure, the vector remains unchanged if vec is non-NULL.
 *
 * @note The number of elements and the stored data are preserved.
 * @note If the current capacity is sufficient, the function succeeds without
 *       reallocating storage.
 */
int vector_reserve(struct vector *vec, size_t capacity);

/**
 * @brief Reduces the capacity to the current size.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL, the element size is zero, or memory reallocation
 *         fails.
 *
 * @post On failure, the vector remains unchanged if vec is non-NULL.
 *
 * @note The number of elements and the stored data are preserved.
 * @note If the vector is empty, any allocated storage is released.
 * @note If the size equals the capacity, no reallocation occurs.
 */
int vector_shrink_to_fit(struct vector *vec);

/* Element access */
/**
 * @brief Copies the element at the specified index into the output object.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL, out is NULL, the element size is zero, or the index
 *         is out of range.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int vector_get(const struct vector *vec, size_t index, void *out);

/**
 * @brief Replaces the element at the specified index with a copy of the
 *        supplied value.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL, value is NULL, the element size is zero, or the
 *         index is out of range.
 *
 * @post On failure, the vector remains unchanged if vec is non-NULL.
 *
 * @note The size and capacity remain unchanged.
 */
int vector_set(struct vector *vec, size_t index, const void *value);

/* Modifiers */
/**
 * @brief Appends a copy of the supplied value.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL, value is NULL, the element size is zero, the vector
 *         is full and its capacity is at the maximum representable value, or
 *         memory allocation fails.
 *
 * @post On failure, the vector remains unchanged if vec is non-NULL.
 *
 * @note The capacity grows automatically when necessary.
 */
int vector_push_back(struct vector *vec, const void *value);

/**
 * @brief Copies the last element into the output object and removes it.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL, out is NULL, the element size is zero, or the vector
 *         is empty.
 *
 * @post On failure, the vector remains unchanged if vec is non-NULL, and the
 *       output object remains unchanged if out is non-NULL.
 *
 * @note The capacity remains unchanged.
 */
int vector_pop_back(struct vector *vec, void *out);

/**
 * @brief Inserts a copy of the supplied value at the specified index.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL, value is NULL, the element size is zero, index
 *         exceeds the size, the vector is full and its capacity is at the
 *         maximum representable value, or memory allocation fails.
 *
 * @post On failure, the vector remains unchanged if vec is non-NULL.
 *
 * @note Subsequent elements are shifted to the right.
 * @note If index equals the size, the element is appended.
 * @note The capacity grows automatically when necessary.
 */
int vector_insert(struct vector *vec, size_t index, const void *value);

/**
 * @brief Removes the element at the specified index.
 *
 * @retval 0 Success.
 * @retval -1 vec is NULL, the element size is zero, or the index is out of
 *         range.
 *
 * @post On failure, the vector remains unchanged if vec is non-NULL.
 *
 * @note Subsequent elements are shifted to the left.
 * @note The capacity remains unchanged.
 */
int vector_erase(struct vector *vec, size_t index);

/**
 * @brief Removes all elements from the vector.
 *
 * @note The capacity and element size remain unchanged.
 * @note Passing NULL has no effect.
 * @note Zero-initialized and previously destroyed vectors are also accepted.
 */
void vector_clear(struct vector *vec);

#endif
