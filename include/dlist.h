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
 * - Node pointers returned by this API are non-owning references.
 * - The caller must not free nodes directly.
 * - A non-NULL node argument must refer to a valid node.
 * - If both list and node are non-NULL, node must belong to list.
 * - Inserting or replacing elements does not invalidate existing node pointers.
 * - Removing an element invalidates only pointers to the removed node.
 * - Clearing or destroying the list invalidates pointers to all nodes owned by
 *   that list.
 * - Callbacks must not modify the list or its stored elements, directly or
 *   indirectly.
 * - Pointers to stored elements passed to callbacks refer to byte storage.
 *   Callbacks must use memcpy() to copy the stored representation into an
 *   object of the appropriate type before accessing it as a typed value.
 * - Pointers to stored elements passed to callbacks must not be retained after
 *   the callback returns.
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
 * @brief Inserts a copy of the specified element immediately before the
 *        specified node.
 *
 * @param list The list to modify.
 * @param node A pointer to the node before which to insert the element.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, node is NULL, value is NULL, the element count
 *            would overflow, or memory allocation fails.
 *
 * @post On success, the list size is increased by one.
 * @post On failure, the list remains unchanged.
 */
int dlist_insert_before(struct dlist *list, struct dlist_node *node,
                        const void *value);

/**
 * @brief Inserts a copy of the specified element immediately after the
 *        specified node.
 *
 * @param list The list to modify.
 * @param node A pointer to the node after which to insert the element.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, node is NULL, value is NULL, the element count
 *            would overflow, or memory allocation fails.
 *
 * @post On success, the list size is increased by one.
 * @post On failure, the list remains unchanged.
 */
int dlist_insert_after(struct dlist *list, struct dlist_node *node,
                       const void *value);

/**
 * @brief Removes the specified node from the list.
 *
 * @param list The list to modify.
 * @param node The node to remove.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL or node is NULL.
 *
 * @post On success, the list size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the list and any non-NULL output object remain unchanged.
 */
int dlist_erase_node(struct dlist *list, struct dlist_node *node, void *out);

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

/* Iteration */
/**
 * @brief Returns the first node, or NULL if list is NULL or empty.
 */
struct dlist_node *dlist_begin(const struct dlist *list);

/**
 * @brief Returns the end marker for forward traversal.
 *
 * @return Always NULL.
 */
struct dlist_node *dlist_end(const struct dlist *list);

/**
 * @brief Returns the next node, or NULL if node is NULL or the last node.
 */
struct dlist_node *dlist_next(const struct dlist_node *node);

/**
 * @brief Returns the last node, or NULL if list is NULL or empty.
 */
struct dlist_node *dlist_rbegin(const struct dlist *list);

/**
 * @brief Returns the end marker for reverse traversal.
 *
 * @return Always NULL.
 */
struct dlist_node *dlist_rend(const struct dlist *list);

/**
 * @brief Returns the previous node, or NULL if node is NULL or the first node.
 */
struct dlist_node *dlist_prev(const struct dlist_node *node);

/* Node Access */
/**
 * @brief Returns the node at the specified index, or NULL if list is NULL or
 *        index is out of range.
 */
struct dlist_node *dlist_node_at(const struct dlist *list, size_t index);

/**
 * @brief Copies the element stored in the specified node to the destination
 *        object.
 *
 * @param list The list to access.
 * @param node The node from which to retrieve the element.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, node is NULL, or out is NULL.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 * @post The list remains unchanged.
 */
int dlist_node_get(const struct dlist *list, const struct dlist_node *node,
                   void *out);

/**
 * @brief Replaces the element stored in the specified node with a copy of
 *        value.
 *
 * @param list The list to modify.
 * @param node The node to modify.
 * @param value A pointer to the replacement element.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, node is NULL, or value is NULL.
 *
 * @post On failure, the list remains unchanged if list is non-NULL.
 * @post The list structure and element count remain unchanged.
 */
int dlist_node_set(struct dlist *list, struct dlist_node *node,
                   const void *value);

/* Search and callback-based traversal */
/**
 * @brief Callback function type for testing element equality.
 *
 * @param lhs A pointer to the left-hand operand.
 * @param rhs A pointer to the right-hand operand.
 *
 * @return true if the elements are equal, false otherwise.
 */
typedef bool (*dlist_equal_fn)(const void *lhs, const void *rhs);

/**
 * @brief Callback function type for testing an element against a
 *        condition.
 *
 * @param element A pointer to the element to test.
 * @param context The context supplied by the caller.
 *
 * @return true if the element satisfies the condition, false otherwise.
 *
 * @note The callback may modify the object pointed to by context.
 */
typedef bool (*dlist_predicate_fn)(const void *element, void *context);

/**
 * @brief Callback function type for list traversal.
 *
 * @param element A pointer to the current element.
 * @param context The context supplied by the caller.
 *
 * @note The callback may modify the object pointed to by context.
 */
typedef void (*dlist_visit_fn)(const void *element, void *context);

/**
 * @brief Finds the first node whose element compares equal to value.
 *
 * Elements are compared from head to tail by calling equal(element, value).
 * The search stops at the first match.
 *
 * @param list The list to search.
 * @param value A pointer to the value to find.
 * @param equal The callback used to compare elements.
 *
 * @return A pointer to the first matching node, or NULL if list, value, or
 *         equal is NULL, list is empty, or if no matching node is found.
 *
 * @post The list remains unchanged if list is non-NULL.
 *
 * @note This function does not allocate memory.
 */
struct dlist_node *dlist_find(const struct dlist *list, const void *value,
                              dlist_equal_fn equal);

/**
 * @brief Finds the first node whose element satisfies the predicate.
 *
 * Elements are tested from head to tail by calling predicate(element, context).
 * The search stops at the first match.
 *
 * @param list The list to search.
 * @param predicate The callback used to test each element.
 * @param context The context passed to the predicate.
 *
 * @return A pointer to the first matching node, or NULL if list or predicate is
 *         NULL, list is empty, or if no matching node is found.
 *
 * @post The list remains unchanged if list is non-NULL.
 *
 * @note context may be NULL only if the predicate permits it.
 * @note This function does not allocate memory.
 */
struct dlist_node *dlist_find_if(const struct dlist *list,
                                 dlist_predicate_fn predicate, void *context);

/**
 * @brief Calls the callback function for each element.
 *
 * The callback is invoked once per element, from head to tail.
 *
 * @param list The list to traverse.
 * @param visit The callback function to invoke.
 * @param context The context passed to the callback.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL or visit is NULL.
 *
 * @post The list remains unchanged if list is non-NULL.
 *
 * @note context may be NULL if visit permits it.
 * @note For an empty list with a valid callback, this function returns 0
 *       without invoking the callback.
 */
int dlist_foreach(const struct dlist *list, dlist_visit_fn visit,
                  void *context);

/* List operations */
/**
 * @brief Reverses the order of nodes in the list.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL or list->element_size is zero.
 *
 * @post On success, the element count, element size, and stored values remain
 *       unchanged.
 * @post Existing node pointers remain valid.
 * @post On failure, the list remains unchanged if list is non-NULL.
 *
 * @note A zero-initialized list may be passed to this function and results in
 *       an error.
 * @note Empty and single-element lists remain unchanged.
 * @note This function neither allocates nor frees memory.
 * @note This function does not copy the elements.
 */
int dlist_reverse(struct dlist *list);

/**
 * @brief Appends all nodes from src to the end of dst.
 *
 * Ownership of the nodes in src is transferred to dst on success.
 *
 * @param dst The destination list.
 * @param src The source list.
 *
 * @retval 0 Success.
 * @retval -1 If dst or src is NULL, dst equals src, either element size is
 *            zero, the element sizes differ, or the combined element count
 *            would overflow.
 *
 * @pre If the element sizes match, the caller must ensure that both lists store
 *      elements of compatible types.
 *
 * @post On success, the relative order of elements within each list is
 *       preserved.
 * @post On success, src is empty and both lists retain their element sizes.
 * @post On success, existing node pointers remain valid. Nodes previously
 *       belonging to src now belong to dst.
 * @post On failure, dst remains unchanged if dst is non-NULL, and src remains
 *       unchanged if src is non-NULL.
 *
 * @note The element sizes must match even if either or both lists are empty.
 * @note This function neither allocates nor frees memory.
 * @note This function does not copy the elements.
 * @note src can be reused without reinitialization.
 * @note A zero-initialized list may be passed as either argument and results in
 *       an error.
 */
int dlist_concat(struct dlist *dst, struct dlist *src);

#endif
