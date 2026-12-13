# Singly Linked List

Version: v0.1

## 1. Overview

This is a singly linked list implementation written in C11 that stores values of type `int`.
It provides basic operations such as insertion, removal, element access, and state queries.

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
- All nodes are released when the list is destroyed or cleared.
- Copying the list structure does not duplicate its nodes and must not be used to create another owner.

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
| `slist_clear` | Remove all elements. | O(n) |
| `slist_front` | Retrieve the first element without removing it. | O(1) |
| `slist_back` | Retrieve the last element without removing it. | O(1) |

The list requires O(n) storage, and all operations use O(1) auxiliary space.
Memory allocation and deallocation costs are excluded from the complexity analysis.

See [slist.h](../include/slist.h) for detailed API contracts.

## 4. Usage

```c
#include "slist.h"

#include <stdlib.h>

int main(void) {
  struct slist list;
  if (slist_init(&list) != 0) {
    return EXIT_FAILURE;
  }

  if (slist_push_back(&list, 20) != 0 ||
      slist_push_front(&list, 10) != 0 ||
      slist_push_back(&list, 30) != 0) {
      slist_destroy(&list);
      return EXIT_FAILURE;
  }
  
  int value;
  if (slist_front(&list, &value) != 0 || value != 10) {
      slist_destroy(&list);
      return EXIT_FAILURE;
  }

  if (slist_pop_front(&list, &value) != 0 || value != 10) {
      slist_destroy(&list);
      return EXIT_FAILURE;
  }

  slist_destroy(&list);
  return EXIT_SUCCESS;
}
```
