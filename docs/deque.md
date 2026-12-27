# Deque

Version: v0.1

## 1. Overview

A generic deque implementation written in C11.

A deque (double-ended queue) allows insertion, removal, and access at both ends.
It can be used to implement both FIFO and LIFO behavior.

Each deque stores elements of the same type and fixed size.
The element size is specified at initialization, and elements are copied by value.

A doubly linked list is used as the underlying data structure.

## 2. Design

### Internal representation

- The deque internally owns a dlist.
- The front element of the deque corresponds to the head element of the dlist.
- The back element of the deque corresponds to the tail element of the dlist.
- Insertion, removal, and access at both ends are delegated to the dlist.
- Memory allocation and deallocation are also delegated to the dlist.
- The deque API does not provide access to an arbitrary index.
- Maintaining both head and tail pointers and linking nodes in both directions
  allows insertion and removal at either end in O(1) time without traversing the list.

See [Doubly Linked List](dlist.md) for details about the underlying implementation.

### Invariants

For an initialized deque:

- The underlying dlist satisfies its own invariants.
- The deque size equals the dlist size.
- The deque is empty if and only if the dlist is empty.
- If the deque is not empty, its front element is the head element of the dlist.
- If the deque is not empty, its back element is the tail element of the dlist.
- If the deque contains exactly one element, its front and back refer to the same element.

### Ownership

- The deque owns its allocated storage through the underlying dlist.
- Elements are copied by value.
- For pointer elements, only the pointer values are copied.
  The objects they point to are not copied.
- The caller is responsible for managing resources referenced by stored elements.
- Copying the deque structure does not duplicate the underlying storage
  and must not be used to create another owner.

## 3. Operations

| Operation | Description | Time |
| --- | --- | --- |
| `deque_init` | Initialize the deque. | O(1) |
| `deque_destroy` | Release the allocated storage. | O(n) |
| `deque_size` | Return the number of elements. | O(1) |
| `deque_is_empty` | Check whether the deque is empty. | O(1) |
| `deque_front` | Retrieve the front element without removing it. | O(1) |
| `deque_back` | Retrieve the back element without removing it. | O(1) |
| `deque_push_front` | Insert a copy of an element at the front. | O(1) |
| `deque_push_back` | Insert a copy of an element at the back. | O(1) |
| `deque_pop_front` | Remove and retrieve the front element. | O(1) |
| `deque_pop_back` | Remove and retrieve the back element. | O(1) |
| `deque_clear` | Remove all elements while retaining the element size. | O(n) |

Let `n` denote the size before the operation.
The element size is treated as a constant.
Memory allocation and deallocation are assumed to take constant time.
Time complexities are worst-case unless otherwise specified.

All operations use O(1) auxiliary space, excluding storage for deque elements
and allocator-internal storage.

See [deque.h](../include/deque.h) for detailed API contracts.

## 4. Usage

```c
#include "deque.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    return EXIT_FAILURE;
  }

  int status = EXIT_FAILURE;

  if (deque_push_back(&deque, &(int){20}) != 0 ||
      deque_push_front(&deque, &(int){10}) != 0 ||
      deque_push_back(&deque, &(int){30}) != 0) {
    goto cleanup;
  }

  int out = 0;

  if (deque_front(&deque, &out) != 0 || out != 10) {
    goto cleanup;
  }

  printf("Front: %d\n", out);

  out = 0;

  if (deque_back(&deque, &out) != 0 || out != 30) {
    goto cleanup;
  }

  printf("Back: %d\n", out);

  out = 0;

  if (deque_pop_front(&deque, &out) != 0 || out != 10) {
    goto cleanup;
  }

  printf("Pop front: %d\n", out);

  out = 0;

  if (deque_pop_back(&deque, &out) != 0 || out != 30) {
    goto cleanup;
  }

  printf("Pop back: %d\n", out);

  out = 0;

  if (deque_pop_front(&deque, &out) != 0 || out != 20) {
    goto cleanup;
  }

  printf("Pop front: %d\n", out);

  status = EXIT_SUCCESS;

cleanup:
  deque_destroy(&deque);
  return status;
}
```

Expected output:

```text
Front: 10
Back: 30
Pop front: 10
Pop back: 30
Pop front: 20
```
