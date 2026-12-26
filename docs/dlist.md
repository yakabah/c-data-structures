# Doubly Linked List

Version: v0.3

## 1. Overview

A generic doubly linked list implementation written in C11.

Each list stores elements of the same type and fixed size.
The element size is specified at initialization, and elements are copied by value.

It provides constant-time insertion and removal at both ends for a fixed element size.

It also supports state queries, index-based and node-based operations,
bidirectional traversal, search, reversal, and concatenation.

## 2. Design

### Internal representation

```text
           head                      tail
            |                         |
            v                         v
NULL <---- [10] <-----> [20] <-----> [30] ----> NULL

size = 3
element_size = sizeof(int)
```
- Each node stores pointers to the previous and next nodes, along with the element data.
- Element data is stored in a flexible array member, allowing each node and its data to share a single allocation.
- The list maintains pointers to the first and last nodes.
- Bidirectional links allow constant-time insertion and removal at both ends for a fixed element size.
- The list tracks the number of elements.
- The element size is stored once in the list and shared by all nodes.
- The node structure is private to the implementation.
- All element indices are zero-based.
- Index-based traversal starts from either `head` or `tail`, whichever is closer to the target index.

### Invariants

- If the list is empty, both `head` and `tail` are `NULL`, and `size` is zero.
- If the list is non-empty, both `head` and `tail` are non-NULL.
- If `size == 1`, `head == tail`.
- If `size > 1`, `head != tail`.
- If the list is non-empty, `head->prev` and `tail->next` are `NULL`.
- For every node `n` with a non-NULL `next`, `n->next->prev == n`.
- For every node `n` with a non-NULL `prev`, `n->prev->next == n`.
- Forward traversal from `head` and backward traversal from `tail` visit the same nodes in opposite orders.
- Each traversal visits exactly `size` nodes.
- Neither forward nor backward traversal contains a cycle.
- An initialized list has a non-zero `element_size`.
- The element size remains unchanged until the list is destroyed.

### Ownership

- The list owns all its nodes.
- All owned nodes are released when the list is destroyed or cleared.
- Copying the list structure does not duplicate its nodes and must not be used to create another owner.
- Node pointers returned by the API are non-owning references.
- Insertion, element replacement, and reversal preserve existing node pointers.
- Removing a node invalidates pointers to that node.
- Clearing or destroying the list invalidates all pointers to its nodes.
- Concatenation transfers ownership of the source nodes to the destination list without copying or reallocating them.
- Existing node pointers remain valid after concatenation.
- Elements are copied by value using `memcpy()`.
- For pointer elements, only the pointer value is copied.
- The caller is responsible for managing resources referenced by stored elements.

### Callbacks

- `dlist_find` uses an equality callback to compare elements.
- `dlist_find_if` uses a predicate callback to test elements against a condition.
- `dlist_foreach` invokes a visitor callback for each element.
- Predicate and visitor callbacks accept a caller-supplied context pointer.
- Stored elements are represented as byte arrays. Callbacks must use `memcpy()` to copy the data into appropriately typed objects before accessing their values.
- Callbacks must not modify the list or its stored elements, directly or indirectly.
- Pointers to stored elements passed to callbacks must not be retained after the callback returns.

## 3. Operations

| Operation | Description | Time |
| --- | --- | --- |
| `dlist_init` | Initialize the list. | O(1) |
| `dlist_destroy` | Release all nodes and reset the list. | O(n) |
| `dlist_size` | Return the number of elements. | O(1) |
| `dlist_is_empty` | Check whether the list is empty. | O(1) |
| `dlist_push_front` | Insert at the front. | O(1) |
| `dlist_push_back` | Insert at the back. | O(1) |
| `dlist_pop_front` | Remove and optionally retrieve the first element. | O(1) |
| `dlist_pop_back` | Remove and optionally retrieve the last element. | O(1) |
| `dlist_insert` | Insert at the specified index. | O(n) |
| `dlist_erase` | Remove and optionally retrieve the element at the specified index. | O(n) |
| `dlist_insert_before` | Insert immediately before the specified node. | O(1) |
| `dlist_insert_after` | Insert immediately after the specified node. | O(1) |
| `dlist_erase_node` | Remove and optionally retrieve the element at the specified node. | O(1) |
| `dlist_clear` | Remove all elements while retaining the element size. | O(n) |
| `dlist_front` | Retrieve the first element without removing it. | O(1) |
| `dlist_back` | Retrieve the last element without removing it. | O(1) |
| `dlist_get` | Retrieve the element at the specified index. | O(n) |
| `dlist_set` | Replace the element at the specified index. | O(n) |
| `dlist_begin` | Return the first node. | O(1) |
| `dlist_end` | Return the end marker for forward traversal. | O(1) |
| `dlist_next` | Return the next node. | O(1) |
| `dlist_rbegin` | Return the last node. | O(1) |
| `dlist_rend` | Return the end marker for reverse traversal. | O(1) |
| `dlist_prev` | Return the previous node. | O(1) |
| `dlist_node_at` | Return the node at the specified index. | O(n) |
| `dlist_node_get` | Retrieve the element stored in the specified node. | O(1) |
| `dlist_node_set` | Replace the element stored in the specified node. | O(1) |
| `dlist_find` | Find the first node whose element compares equal to the specified value. | O(n) |
| `dlist_find_if` | Find the first node whose element satisfies the predicate. | O(n) |
| `dlist_foreach` | Invoke a callback for each element. | O(n) |
| `dlist_reverse` | Reverse the order of nodes in place. | O(n) |
| `dlist_concat` | Append all nodes from the source list to the destination list. | O(1) |

Time complexities are given for the worst case, where `n` is the number of elements and the element size is treated as constant.

Insertion and removal at either end using `dlist_insert` and `dlist_erase` take O(1) time.

The list requires O(n) storage, and all operations use O(1) auxiliary space.

Memory allocation, deallocation, and callback execution costs are excluded from the complexity analysis.

If the element size `s` is considered separately, copying an element takes O(s) time, and the list requires O(ns) storage.

See [dlist.h](../include/dlist.h) for detailed API contracts.

## 4. Usage

```c
#include "dlist.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
  struct dlist list;

  if (dlist_init(&list, sizeof(int)) != 0) {
    return EXIT_FAILURE;
  }

  int status = EXIT_FAILURE;

  if (dlist_push_back(&list, &(int){10}) != 0 ||
      dlist_push_back(&list, &(int){30}) != 0) {
    goto cleanup;
  }

  struct dlist_node *target = dlist_node_at(&list, 1);

  if (target == NULL) {
    goto cleanup;
  }

  if (dlist_insert_before(&list, target, &(int){20}) != 0) {
    goto cleanup;
  }

  printf("Forward:");

  for (struct dlist_node *node = dlist_begin(&list);
       node != dlist_end(&list);
       node = dlist_next(node)) {
    int value;

    if (dlist_node_get(&list, node, &value) != 0) {
      goto cleanup;
    }

    printf(" %d", value);
  }

  putchar('\n');

  printf("Backward:");

  for (struct dlist_node *node = dlist_rbegin(&list);
       node != dlist_rend(&list);
       node = dlist_prev(node)) {
    int value;

    if (dlist_node_get(&list, node, &value) != 0) {
      goto cleanup;
    }

    printf(" %d", value);
  }

  putchar('\n');

  status = EXIT_SUCCESS;

cleanup:
  dlist_destroy(&list);
  return status;
}
```

Expected output:

```text
Forward: 10 20 30
Backward: 30 20 10
```
