# Singly Linked List

Version: v0.3

## 1. Overview

A generic singly linked list implementation written in C11.

Each list stores elements of the same type and fixed size.
The element size is specified at initialization, and elements are copied by value.

It provides insertion, removal, element access, state queries, node-based operations, traversal, search, reversal, and concatenation.

## 2. Design

### Internal representation
```
        head                 tail
          |                    |
          v                    v
        [10] ----> [20] ----> [30] ----> NULL

        size = 3
        element_size = sizeof(int)
```

- Each node stores a pointer to the next node, the element size, and the element data.
- Element data is stored in a flexible array member, allowing each node and its data to be allocated together in a single allocation.
- Each node retains the element size so that node-based access does not require a reference to the owning list.
- The list maintains pointers to the first and last nodes to enable constant-time insertion at both ends for a fixed element size.
- The list tracks the number of elements and the element size in bytes.
- The node structure is private to the implementation.

### Invariants

- If the list is empty, both `head` and `tail` are `NULL`, and `size` is zero.
- If the list is non-empty, both `head` and `tail` are non-NULL.
- If `size == 1`, `head == tail`.
- If `size > 1`, `head != tail`.
- If the list is non-empty, `tail->next` is `NULL`, and `tail` points to the last node reachable from `head`.
- The number of nodes reachable from `head` equals `size`.
- The list contains no cycles.
- An initialized list has a non-zero `element_size`.
- All nodes have the same element size as the owning list.
- The element size remains unchanged until the list is destroyed.

### Ownership

- The list owns all its nodes.
- All owned nodes are released when the list is destroyed or cleared.
- Copying the list structure does not duplicate its nodes and must not be used to create another owner.
- Node pointers returned by the API are non-owning references.
- Concatenation transfers ownership of the source nodes to the destination list without copying or reallocating them.
- Elements are copied by value using `memcpy()`.
- For pointer elements, only the pointer value is copied.
- The caller is responsible for managing resources referenced by stored elements.

### Callbacks

- `slist_find` uses an equality callback to compare elements.
- `slist_find_if` uses a predicate callback to test elements against a condition.
- `slist_foreach` invokes a visitor callback for each element.
- Predicate and visitor callbacks accept a caller-supplied context pointer.
- Stored elements are represented as byte arrays. Callbacks must use `memcpy()` to copy the data into appropriately typed objects before accessing their values.
- Callbacks must not modify the list or its stored elements during traversal.

## 3. Operations

| Operation | Description | Time |
| --- | --- | --- |
| `slist_init` | Initialize the list. | O(1) |
| `slist_destroy` | Release all nodes. | O(n) |
| `slist_size` | Return the number of elements. | O(1) |
| `slist_is_empty` | Check whether the list is empty. | O(1) |
| `slist_push_front` | Insert at the front. | O(1) |
| `slist_push_back` | Insert at the back. | O(1) |
| `slist_pop_front` | Remove and optionally retrieve the first element. | O(1) |
| `slist_pop_back` | Remove and optionally retrieve the last element. | O(n) |
| `slist_insert` | Insert at the specified index. | O(n) |
| `slist_erase` | Remove and optionally retrieve the element at the specified index. | O(n) |
| `slist_insert_after` | Insert after the specified node. | O(1) |
| `slist_erase_after` | Remove and optionally retrieve the element after the specified node. | O(1) |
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
| `slist_find` | Find the first node whose element compares equal to a value. | O(n) |
| `slist_find_if` | Find the first node whose element satisfies a predicate. | O(n) |
| `slist_foreach` | Invoke a callback for each element. | O(n) |
| `slist_reverse` | Reverse the order of nodes. | O(n) |
| `slist_concat` | Append nodes from another list and transfer ownership. | O(1) |

Time complexities are given for the worst case, where `n` is the number of elements and the element size is treated as constant.

Insertion at either end using `slist_insert` takes O(1) time.
Node-based insertion and removal take O(1) time when the required node pointer is already available.

The list requires O(n) storage, and all operations use O(1) auxiliary space, excluding callback execution.

Memory allocation, deallocation, and callback execution costs are excluded from the complexity analysis.

If the element size `s` is considered separately, copying an element takes O(s) time, and the list requires O(ns) storage.

See [slist.h](../include/slist.h) for detailed API contracts.

## 4. Usage

```c
#include "slist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool int_equal(const void *lhs, const void *rhs) {
  int a;
  int b;

  memcpy(&a, lhs, sizeof(a));
  memcpy(&b, rhs, sizeof(b));

  return a == b;
}

int main(void) {
  struct slist list;

  if (slist_init(&list, sizeof(int)) != 0) {
    return EXIT_FAILURE;
  }

  int status = EXIT_FAILURE;

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (slist_push_back(&list, &values[i]) != 0) {
      goto cleanup;
    }
  }

  const int target = 20;
  struct slist_node *found = slist_find(&list, &target, int_equal);

  if (found == NULL) {
    goto cleanup;
  }

  const int inserted_value = 25;

  if (slist_insert_after(&list, found, &inserted_value) != 0) {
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

Expected output:

```text
30
25
20
10
```
