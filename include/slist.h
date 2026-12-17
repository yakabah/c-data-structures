/**
 * @file slist.h
 * @brief Singly linked list interface.
 */

#ifndef SLIST_H
#define SLIST_H

#include <stdbool.h>
#include <stddef.h>

struct slist_node;

/**
 * @brief A singly linked list that stores values of type int.
 *
 * - The list owns all its nodes.
 * - Copying the list structure must not be used to create another owner.
 * - The caller must not modify the members directly.
 * - Unless otherwise specified, the caller must use an initialized list.
 * - Non-NULL output parameters must point to valid, writable objects that do
 *   not overlap the list structure or its nodes.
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
 */
struct slist {
  struct slist_node *head; /**< Pointer to the first node. */
  struct slist_node *tail; /**< Pointer to the last node. */
  size_t size;             /**< Number of stored elements. */
};

/* Lifecycle */
/**
 * @brief Initializes a list to an empty state.
 *
 * @retval 0 Success.
 * @retval -1 list is NULL.
 *
 * @pre If list is non-NULL, it must point to a valid, writable list object that
 *      does not already own any nodes.
 * @note This function does not allocate memory.
 */
int slist_init(struct slist *list);

/**
 * @brief Releases all nodes and resets the list to an empty state.
 *
 * @note Passing NULL has no effect.
 * @note This function may be called repeatedly.
 * @note The list can be reused without reinitialization.
 */
void slist_destroy(struct slist *list);

/* State */
/**
 * @brief Returns the number of elements, or zero if list is NULL.
 */
size_t slist_size(const struct slist *list);

/**
 * @brief Returns true if the list is empty or list is NULL.
 */
bool slist_is_empty(const struct slist *list);

/* Modifiers */
/**
 * @brief Inserts a value at the front of the list.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, the element count would overflow, or memory
 *            allocation fails.
 *
 * @post On failure, the list remains unchanged if list is non-NULL.
 */
int slist_push_front(struct slist *list, int value);

/**
 * @brief Inserts a value at the back of the list.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, the element count would overflow, or memory
 *            allocation fails.
 *
 * @post On failure, the list remains unchanged if list is non-NULL.
 */
int slist_push_back(struct slist *list, int value);

/**
 * @brief Removes the first element and stores its value in *out.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, out is NULL, or the list is empty.
 *
 * @post On failure, the list remains unchanged if list is non-NULL, and the
 *       output object remains unchanged if out is non-NULL.
 */
int slist_pop_front(struct slist *list, int *out);

/**
 * @brief Removes the last element and stores its value in *out.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, the list is empty, or out is NULL.
 *
 * @post On success, the list size is decreased by one.
 * @post On failure, the list remains unchanged if list is non-NULL.
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int slist_pop_back(struct slist *list, int *out);

/**
 * @brief Inserts a value at the specified index.
 *
 * An index equal to the list size appends the value.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, index is greater than the list size,
 *            the list size would overflow, or memory allocation fails.
 *
 * @post On success, the list size is increased by one.
 * @post On failure, the list remains unchanged if list is non-NULL.
 */
int slist_insert(struct slist *list, size_t index, int value);

/**
 * @brief Removes the element at the specified index and stores its value in
 *        *out.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, out is NULL, or index is out of range.
 *
 * @post On success, the list size is decreased by one.
 * @post On failure, the list remains unchanged if list is non-NULL.
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int slist_erase(struct slist *list, size_t index, int *out);

/**
 * @brief Inserts a value immediately after the specified node.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, node is NULL, the element count would overflow,
 *            or memory allocation fails.
 *
 * @post On success, the list size is increased by one.
 * @post On failure, the list remains unchanged if list is non-NULL.
 */
int slist_insert_after(struct slist *list, struct slist_node *node, int value);

/**
 * @brief Removes the element immediately after the specified node and stores
 *        its value in *out.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, node is NULL, out is NULL, or node has no
 *            successor.
 *
 * @post On success, the list size is decreased by one.
 * @post On failure, the list remains unchanged if list is non-NULL.
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int slist_erase_after(struct slist *list, struct slist_node *node, int *out);

/**
 * @brief Releases all nodes and resets the list to an empty state.
 *
 * @note Passing NULL has no effect.
 * @note The list can be reused without reinitialization.
 */
void slist_clear(struct slist *list);

/* Element access */
/**
 * @brief Stores the value of the first element in *out without modifying the
 *        list.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, out is NULL, or the list is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int slist_front(const struct slist *list, int *out);

/**
 * @brief Stores the value of the last element in *out without modifying the
 *        list.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, out is NULL, or the list is empty.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int slist_back(const struct slist *list, int *out);

/**
 * @brief Stores the value at the specified index in *out without modifying the
 *        list.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL, out is NULL, or index is out of range.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int slist_get(const struct slist *list, size_t index, int *out);

/**
 * @brief Replaces the value at the specified index.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL or index is out of range.
 *
 * @post On failure, the list remains unchanged if list is non-NULL.
 */
int slist_set(struct slist *list, size_t index, int value);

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
 * @brief Stores the value of the specified node in *out.
 *
 * @retval 0 Success.
 * @retval -1 If node is NULL or out is NULL.
 *
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int slist_node_get(const struct slist_node *node, int *out);

/**
 * @brief Replaces the value of the specified node.
 *
 * @retval 0 Success.
 * @retval -1 If node is NULL.
 *
 * @post The list structure and element count remain unchanged.
 */
int slist_node_set(struct slist_node *node, int value);

/* Search and callback-based traversal */

/**
 * @brief Callback function type for list traversal.
 *
 * @param value The current element value.
 * @param ctx The context specified by the caller.
 */
typedef void (*slist_visit_fn)(int value, void *ctx);

/**
 * @brief Finds the first node containing the specified value.
 *
 * @return A pointer to the first matching node, or NULL if list is NULL or no
 *         matching node is found.
 *
 * @post The list remains unchanged if list is non-NULL.
 *
 * @note This function does not allocate memory.
 */
struct slist_node *slist_find(struct slist *list, int value);

/**
 * @brief Calls the callback function for each element.
 *
 * The callback is invoked once per element, from head to tail.
 *
 * @param list The list to traverse.
 * @param visit The callback function to invoke.
 * @param ctx The context passed to the callback.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL or visit is NULL.
 *
 * @pre The callback must not modify the list or list elements during traversal.
 *
 * @post The list remains unchanged if list is non-NULL.
 *
 * @note ctx may be NULL.
 * @note For an empty list with a valid callback, this function returns 0
 *       without invoking the callback.
 */
int slist_foreach(const struct slist *list, slist_visit_fn visit, void *ctx);

/* List operations */

/**
 * @brief Reverses the order of nodes in the list.
 *
 * @retval 0 Success.
 * @retval -1 If list is NULL.
 *
 * @post On success, the element count and the value of each node remain
 *       unchanged.
 *
 * @note Empty and single-element lists remain unchanged.
 * @note This function neither allocates nor frees memory.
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
 * @retval -1 If dst is NULL, src is NULL, dst equals src, or the combined
 *            element count would overflow.
 *
 * @post On success, src is reset to an empty state.
 * @post On failure, dst remains unchanged if dst is non-NULL, and src remains
 *       unchanged if src is non-NULL.
 *
 * @note Empty lists are permitted.
 * @note This function neither allocates nor frees memory.
 */
int slist_concat(struct slist *dst, struct slist *src);

#endif
