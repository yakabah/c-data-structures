/**
 * @file dlist.h
 * @brief Generic doubly linked list interface.
 */

#ifndef DLIST_H
#define DLIST_H

#include <stdbool.h>
#include <stddef.h>

struct dlist_node;

/**
 * @brief A generic doubly linked list.
 *
 * A list stores elements of the same type and fixed size.
 * Elements are copied by value.
 * For pointer elements, only the pointer value is copied.
 * The pointed-to object is not copied or owned by the list.
 *
 * - The list owns all its nodes.
 * - Copying the list structure must not be used to create another owner.
 * - The caller is responsible for managing resources referenced by stored
 *   elements.
 * - The caller must not modify the members directly.
 * - Unless otherwise specified, a non-NULL list argument must refer to
 *   a list successfully initialized by dlist_init() and not yet destroyed.
 * - A zero-initialized list is not an initialized list. It may be passed
 *   to functions that explicitly document support for this state.
 * - Non-NULL source and destination pointers passed to element operations
 *   must point to valid objects of the appropriate type and size that are
 *   readable and writable, respectively. These objects must not overlap
 *   the list structure or its nodes.
 * - The element size is fixed at initialization and remains unchanged
 *   until the list is destroyed.
 * - The list does not provide internal synchronization. The caller must
 *   synchronize concurrent accesses when necessary.
 * - All element indices are zero-based.
 */
struct dlist {
  struct dlist_node *head; /**< Pointer to the first node. */
  struct dlist_node *tail; /**< Pointer to the last node. */
  size_t size;             /**< Number of stored elements. */
  size_t element_size;     /**< Size of each element in bytes. */
};

/* Lifecycle */
/**
 * @brief Initializes a list to an empty state.
 *
 * @param list The list to initialize.
 * @param element_size The size of each element in bytes.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, element_size is zero, or the required node
 *            allocation size would overflow.
 *
 * @pre If list is non-NULL, it must point to a valid, writable list object
 *      that does not already own any nodes.
 *
 * @post On success, the list is empty and its element size is set to
 *       element_size.
 * @post On failure, the list remains unchanged if list is non-NULL.
 *
 * @note The list object need not be initialized.
 * @note This function does not allocate memory.
 */
int dlist_init(struct dlist *list, size_t element_size);

/**
 * @brief Releases all nodes and resets the list.
 *
 * @post If list is non-NULL, all members are reset to their zero-initialized
 *       values.
 *
 * @note Passing NULL has no effect.
 * @note A zero-initialized list is accepted.
 * @note This function may be called repeatedly.
 * @note The list must be reinitialized before reuse.
 */
void dlist_destroy(struct dlist *list);

/* State */
/**
 * @brief Returns the number of elements, or zero if list is NULL.
 */
size_t dlist_size(const struct dlist *list);

/**
 * @brief Returns true if list is NULL or empty.
 */
bool dlist_is_empty(const struct dlist *list);

/* Modifiers */
/**
 * @brief Inserts a copy of the specified element at the front of the list.
 *
 * @param list The list to modify.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, value is NULL, list->element_size is zero, the
 *            element count would overflow, or memory allocation fails.
 *
 * @post On success, the list size is increased by one.
 * @post On failure, the list remains unchanged.
 *
 * @note Passing a zero-initialized list results in failure.
 */
int dlist_push_front(struct dlist *list, const void *value);

/**
 * @brief Inserts a copy of the specified element at the back of the list.
 *
 * @param list The list to modify.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, value is NULL, list->element_size is zero, the
 *            element count would overflow, or memory allocation fails.
 *
 * @post On success, the list size is increased by one.
 * @post On failure, the list remains unchanged.
 *
 * @note Passing a zero-initialized list results in failure.
 */
int dlist_push_back(struct dlist *list, const void *value);

/**
 * @brief Removes the first element from the list.
 *
 * @param list The list to modify.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If list is empty or NULL.
 *
 * @post On success, the list size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the list and any non-NULL output object remain unchanged.
 */
int dlist_pop_front(struct dlist *list, void *out);

/**
 * @brief Removes the last element from the list.
 *
 * @param list The list to modify.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If list is empty or NULL.
 *
 * @post On success, the list size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the list and any non-NULL output object remain unchanged.
 */
int dlist_pop_back(struct dlist *list, void *out);

/**
 * @brief Inserts a copy of the specified element at the specified index.
 *
 * An index equal to the list size appends the value.
 *
 * @param list The list to modify.
 * @param index The index at which to insert the element.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, value is NULL, index is greater than the list
 *            size, list->element_size is zero, the element count would
 *            overflow, or memory allocation fails.
 *
 * @post On success, the list size is increased by one.
 * @post On failure, the list remains unchanged.
 *
 * @note Passing a zero-initialized list results in failure.
 */
int dlist_insert(struct dlist *list, size_t index, const void *value);

/**
 * @brief Removes the element at the specified index.
 *
 * @param list The list to modify.
 * @param index The index of the element to remove.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL or index is greater than or equal to the
 *            list size.
 *
 * @post On success, the list size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the list and any non-NULL output object remain unchanged.
 */
int dlist_erase(struct dlist *list, size_t index, void *out);

/**
 * @brief Removes all elements from the list.
 *
 * @post The list is empty and retains its element size.
 *
 * @note Passing NULL has no effect.
 * @note The list can be reused without reinitialization.
 */
void dlist_clear(struct dlist *list);

/* Element Access */
/**
 * @brief Copies the first element to the destination object.
 *
 * @param list The list to access.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, out is NULL, or the list is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 * @post The list remains unchanged.
 */
int dlist_front(const struct dlist *list, void *out);

/**
 * @brief Copies the last element to the destination object.
 *
 * @param list The list to access.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, out is NULL, or the list is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 * @post The list remains unchanged.
 */
int dlist_back(const struct dlist *list, void *out);

/**
 * @brief Copies the element at the specified index to the destination object.
 *
 * @param list The list to access.
 * @param index The index of the element to retrieve.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, out is NULL, or index is out of range.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 * @post The list remains unchanged.
 */
int dlist_get(const struct dlist *list, size_t index, void *out);

/**
 * @brief Replaces the element at the specified index with a copy of value.
 *
 * @param list The list to modify.
 * @param index The index of the element to replace.
 * @param value A pointer to the replacement element.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, value is NULL, or index is out of range.
 *
 * @post On failure, the list remains unchanged if list is non-NULL.
 * @post The list structure and element count remain unchanged.
 */
int dlist_set(struct dlist *list, size_t index, const void *value);

#endif
