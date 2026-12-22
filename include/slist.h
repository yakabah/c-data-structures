/**
 * @file slist.h
 * @brief Generic singly linked list interface.
 */

#ifndef SLIST_H
#define SLIST_H

#include <stdbool.h>
#include <stddef.h>

struct slist_node;

/**
 * @brief A generic singly linked list.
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
 *   a list successfully initialized by slist_init() and not yet destroyed.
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
 * - Inserting elements does not invalidate existing node pointers.
 * - Reversing or concatenating lists does not invalidate existing node
 *   pointers.
 * - Nodes transferred by concatenation belong to the destination list.
 * - Removing an element invalidates pointers to the removed node.
 * - Clearing or destroying the list invalidates pointers to all nodes owned by
 *   that list.
 * - Non-NULL node arguments must point to live nodes owned by a list.
 * - When both a list and a node are specified, the non-NULL node
 *   must belong to the specified list if the list is non-NULL.
 * - Node membership is not checked at runtime.
 * - Callbacks must read stored elements using memcpy() into appropriately typed
 *   objects.
 * - Callbacks must not retain pointers to stored elements after returning.
 * - Callbacks must not modify the list or its stored elements during traversal.
 */
struct slist {
  struct slist_node *head; /**< Pointer to the first node. */
  struct slist_node *tail; /**< Pointer to the last node. */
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
int slist_init(struct slist *list, size_t element_size);

/**
 * @brief Releases all nodes and resets the list.
 *
 * @post If list is non-NULL, all members are reset to their zero-initialized
 *       values.
 *
 * @note Passing NULL has no effect.
 * @note This function may be called repeatedly.
 * @note The list must be reinitialized before reuse.
 */
void slist_destroy(struct slist *list);

/* State */
/**
 * @brief Returns the number of elements, or zero if list is NULL.
 */
size_t slist_size(const struct slist *list);

/**
 * @brief Returns true if list is NULL or empty.
 */
bool slist_is_empty(const struct slist *list);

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
 */
int slist_push_front(struct slist *list, const void *value);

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
 */
int slist_push_back(struct slist *list, const void *value);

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
int slist_pop_front(struct slist *list, void *out);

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
int slist_pop_back(struct slist *list, void *out);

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
 */
int slist_insert(struct slist *list, size_t index, const void *value);

/**
 * @brief Removes the element at the specified index.
 *
 * @param list The list to modify.
 * @param index The index of the element to remove.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL or index is greater than or equal to the list
 *            size.
 *
 * @post On success, the list size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the list and any non-NULL output object remain unchanged.
 */
int slist_erase(struct slist *list, size_t index, void *out);

/**
 * @brief Inserts a copy of the specified element immediately after the
 *        specified node.
 *
 * @param list The list to modify.
 * @param node A pointer to the node after which to insert the element.
 * @param value A pointer to the element to copy.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, value is NULL, node is NULL, list->element_size
 *            is zero, the element count would overflow, or memory allocation
 *            fails.
 *
 * @post On success, the list size is increased by one.
 * @post On failure, the list remains unchanged.
 */
int slist_insert_after(struct slist *list, struct slist_node *node,
                       const void *value);

/**
 * @brief Removes the element immediately after the specified node.
 *
 * @param list The list to modify.
 * @param node A pointer to the node after which to remove the element.
 * @param out A pointer to the destination object, or NULL to discard the
 *            removed value.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, node is NULL, or node has no successor.
 *
 * @post On success, the list size is decreased by one.
 * @post On success, the removed element is copied to out if out is non-NULL.
 * @post On failure, the list and any non-NULL output object remain unchanged.
 */
int slist_erase_after(struct slist *list, struct slist_node *node, void *out);

/**
 * @brief Removes all elements from the list.
 *
 * @post The list is empty and retains its element size.
 *
 * @note Passing NULL has no effect.
 * @note The list can be reused without reinitialization.
 */
void slist_clear(struct slist *list);

/* Element access */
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
int slist_front(const struct slist *list, void *out);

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
int slist_back(const struct slist *list, void *out);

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
int slist_get(const struct slist *list, size_t index, void *out);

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
int slist_set(struct slist *list, size_t index, const void *value);

/* Traversal and node access */
/**
 * @brief Returns a pointer to the first node.
 *
 * @return A pointer to the first node, or NULL if list is NULL or the list is
 *         empty.
 */
struct slist_node *slist_begin(struct slist *list);

/**
 * @brief Returns the end marker for list traversal.
 *
 * @return Always NULL.
 *
 * @note The list argument may be NULL.
 * @note The end marker does not represent a valid node.
 */
struct slist_node *slist_end(const struct slist *list);

/**
 * @brief Returns a pointer to the next node.
 *
 * @return A pointer to the next node, or NULL if node is NULL or has no
 *         successor.
 */
struct slist_node *slist_next(struct slist_node *node);

/**
 * @brief Returns a pointer to the node at the specified index.
 *
 * @return A pointer to the specified node, or NULL if list is NULL or index is
 *         out of range.
 */
struct slist_node *slist_node_at(struct slist *list, size_t index);

/**
 * @brief Copies the element of the specified node to the destination object.
 *
 * @param node The node from which to retrieve the element.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If node is NULL or out is NULL.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 * @post The node remains unchanged.
 */
int slist_node_get(const struct slist_node *node, void *out);

/**
 * @brief Replaces the element stored in the specified node.
 *
 * @param node The node to modify.
 * @param value A pointer to the replacement element.
 *
 * @retval 0 Success.
 * @retval -1 If node is NULL or value is NULL.
 *
 * @post On failure, the node remains unchanged if node is non-NULL.
 * @post The list structure and element count remain unchanged.
 */
int slist_node_set(struct slist_node *node, const void *value);

/* Search and callback-based traversal */
/**
 * @brief Callback function type for testing element equality.
 *
 * @param lhs A pointer to the left-hand operand.
 * @param rhs A pointer to the right-hand operand.
 *
 * @return true if the elements are equal, false otherwise.
 */
typedef bool (*slist_equal_fn)(const void *lhs, const void *rhs);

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
typedef bool (*slist_predicate_fn)(const void *element, void *context);

/**
 * @brief Callback function type for list traversal.
 *
 * @param element A pointer to the current element.
 * @param context The context supplied by the caller.
 *
 * @note The callback may modify the object pointed to by context.
 */
typedef void (*slist_visit_fn)(const void *element, void *context);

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
 *         equal is NULL, or if no matching node is found.
 *
 * @post The list remains unchanged if list is non-NULL.
 *
 * @note This function does not allocate memory.
 */
struct slist_node *slist_find(struct slist *list, const void *value,
                              slist_equal_fn equal);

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
 *         NULL, or if no matching node is found.
 *
 * @post The list remains unchanged if list is non-NULL.
 *
 * @note context may be NULL if the predicate permits it.
 * @note This function does not allocate memory.
 */
struct slist_node *slist_find_if(struct slist *list,
                                 slist_predicate_fn predicate, void *context);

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
int slist_foreach(const struct slist *list, slist_visit_fn visit,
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
 * @post On failure, the list remains unchanged if list is non-NULL.
 *
 * @note Empty and single-element lists remain unchanged.
 * @note This function neither allocates nor frees memory.
 * @note This function does not copy the elements.
 */
int slist_reverse(struct slist *list);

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
 * @post On failure, dst remains unchanged if dst is non-NULL, and src remains
 *       unchanged if src is non-NULL.
 *
 * @note The element sizes must match even if either or both lists are empty.
 * @note This function neither allocates nor frees memory.
 * @note This function does not copy the elements.
 * @note src can be reused without reinitialization.
 */
int slist_concat(struct slist *dst, struct slist *src);

#endif
