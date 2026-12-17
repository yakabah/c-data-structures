# Singly Linked List

Version: v0.2

## 1. Overview

This is a singly linked list implementation written in C11 that stores values of type `int`.

It provides insertion, removal, element access, state queries, node-based operations, traversal, search, reversal, and concatenation.

## 2. Design

### Internal representation
```
        head                 tail
          |                    |
          v                    v
        [10] ----> [20] ----> [30] ----> NULL

        size = 3
```

- Each node stores an integer value and a pointer to the next node.
- Nodes are individually allocated on the heap.
- The list maintains pointers to the first and last nodes to enable constant-time insertion at both ends.
- It also keeps track of the number of elements.
- The node structure is private to the implementation.

### Invariants

- If the list is empty, both `head` and `tail` are `NULL`, and `size` is zero.
- If the list is non-empty, both `head` and `tail` are non-NULL.
- If `size == 1`, `head == tail`.
- If `size > 1`, `head != tail`.
- If the list is non-empty, `tail->next` is `NULL`, and `tail` points to the last node reachable from `head`.
- The number of nodes reachable from `head` equals `size`.
- The list contains no cycles.

### Ownership

- The list owns all its nodes.
- All owned nodes are released when the list is destroyed or cleared.
- Copying the list structure does not duplicate its nodes and must not be used to create another owner.
- Node pointers returned by the API are non-owning references.
- Concatenation transfers ownership of the source nodes to the destination list without copying or reallocating them.

## 3. Operations

| Operation | Description | Time |
| --- | --- | --- |
| `slist_init` | Initialize the list. | O(1) |
| `slist_destroy` | Release all nodes. | O(n) |
| `slist_size` | Return the number of elements. | O(1) |
| `slist_is_empty` | Check whether the list is empty. | O(1) |
| `slist_push_front` | Insert at the front. | O(1) |
| `slist_push_back` | Insert at the back. | O(1) |
| `slist_pop_front` | Remove and retrieve the first element. | O(1) |
| `slist_pop_back` | Remove and retrieve the last element. | O(n) |
| `slist_insert` | Insert at the specified index. | O(n) |
| `slist_erase` | Remove and retrieve the element at the specified index. | O(n) |
| `slist_insert_after` | Insert after the specified node. | O(1) |
| `slist_erase_after` | Remove and retrieve the element after the specified node. | O(1) |
| `slist_clear` | Remove all elements. | O(n) |
| `slist_front` | Retrieve the first element without removing it. | O(1) |
| `slist_back` | Retrieve the last element without removing it. | O(1) |
| `slist_get` | Retrieve the element at the specified index. | O(n) |
| `slist_set` | Replace the element at the specified index. | O(n) |
| `slist_begin` | Return a pointer to the first node. | O(1) |
| `slist_end` | Return the end sentinel. | O(1) |
| `slist_next` | Return a pointer to the next node. | O(1) |
| `slist_node_at` | Return a pointer to the node at the specified index. | O(n) |
| `slist_node_get` | Retrieve the value stored in a node. | O(1) |
| `slist_node_set` | Replace the value stored in a node. | O(1) |
| `slist_find` | Find the first node containing the specified value. | O(n) |
| `slist_foreach` | Invoke a callback for each element. | O(n) |
| `slist_reverse` | Reverse the order of nodes. | O(n) |
| `slist_concat` | Append nodes from another list and transfer ownership. | O(1) |

Time complexities are given for the worst case, where `n` is the number of elements.

Insertion at either end using `slist_insert` takes O(1) time.
Node-based insertion and removal take O(1) time when the required node pointer is already available.

The list requires O(n) storage, and all operations use O(1) auxiliary space, excluding callback execution.

Memory allocation, deallocation, and callback execution costs are excluded from the complexity analysis.

See [slist.h](../include/slist.h) for detailed API contracts.

## 4. Usage

```c
#include "slist.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
  struct slist list;

  if (slist_init(&list) != 0) {
    return EXIT_FAILURE;
  }

  int status = EXIT_FAILURE;

  if (slist_push_back(&list, 10) != 0 ||
      slist_push_back(&list, 20) != 0 ||
      slist_push_back(&list, 30) != 0) {
    goto cleanup;
  }

  struct slist_node *found = slist_find(&list, 20);

  if (found == NULL) {
    goto cleanup;
  }

  if (slist_insert_after(&list, found, 25) != 0) {
    goto cleanup;
  }

  if (slist_reverse(&list) != 0) {
    goto cleanup;
  }

  for (struct slist_node *node = slist_begin(&list);
       node != slist_end(&list);
       node = slist_next(node)) {
    int value;

    if (slist_node_get(node, &value) != 0) {
      goto cleanup;
    }

    printf("%d\n", value);
  }

  status = EXIT_SUCCESS;

cleanup:
  slist_destroy(&list);
  return status;
}
```
