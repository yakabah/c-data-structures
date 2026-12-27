# Queue

Version: v0.1

## 1. Overview

A generic queue implementation written in C11.

The queue structure follows the First In, First Out (FIFO) principle.

Each queue stores elements of the same type and fixed size.
The element size is specified at initialization, and elements are copied by value.

A singly linked list is used as the underlying data structure.

It provides enqueue, dequeue, and peek operations, as well as state queries and clearing.

## 2. Design

### Internal representation

- The queue internally owns a slist.
- The front element of the queue corresponds to the head element of the slist.
- The back element of the queue corresponds to the tail element of the slist.
- `enqueue` appends an element to the back of the slist.
- `dequeue` removes and retrieves the front element of the slist.
- `peek` retrieves the front element of the slist without removing it.
- Memory allocation and deallocation are delegated to the slist.
- The queue API does not provide access to an arbitrary index.
- Maintaining both head and tail pointers allows `enqueue`, `dequeue`, and `peek` to run
  in O(1) time without traversing the list.

See [Singly Linked List](slist.md) for details about the underlying implementation.

### Invariants

For an initialized queue:

- The underlying slist satisfies its own invariants.
- The queue size equals the slist size.
- The queue is empty if and only if the slist is empty.
- If the queue is not empty, its front element is the head element of the slist.
- If the queue is not empty, its back element is the tail element of the slist.

### Ownership

- The queue owns its allocated storage through the underlying slist.
- Elements are copied by value.
- For pointer elements, only the pointer values are copied.
  The objects they point to are not copied.
- The caller is responsible for managing resources referenced by stored elements.
- Copying the queue structure does not duplicate the underlying storage and must not be used to create another owner.

## 3. Operations

| Operation | Description | Time |
| --- | --- | --- |
| `queue_init` | Initialize the queue. | O(1) |
| `queue_destroy` | Release the allocated storage. | O(n) |
| `queue_size` | Return the number of elements. | O(1) |
| `queue_is_empty` | Check whether the queue is empty. | O(1) |
| `queue_peek` | Retrieve the front element without removing it. | O(1) |
| `queue_enqueue` | Append a copy of an element at the back. | O(1) |
| `queue_dequeue` | Remove and retrieve the front element. | O(1) |
| `queue_clear` | Remove all elements while retaining the element size. | O(n) |

Let `n` denote the size before the operation.
The element size is treated as a constant.
Memory allocation and deallocation are assumed to take constant time.
Time complexities are worst-case unless otherwise specified.

All operations use O(1) auxiliary space, excluding storage for queue elements
and allocator-internal storage.

See [queue.h](../include/queue.h) for detailed API contracts.

## 4. Usage

```c
#include "queue.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    return EXIT_FAILURE;
  }

  int status = EXIT_FAILURE;

  if (queue_enqueue(&queue, &(int){10}) != 0 ||
      queue_enqueue(&queue, &(int){20}) != 0) {
    goto cleanup;
  }

  int out = 0;

  if (queue_peek(&queue, &out) != 0 || out != 10) {
    goto cleanup;
  }

  printf("Front: %d\n", out);

  while (!queue_is_empty(&queue)) {
    if (queue_dequeue(&queue, &out) != 0) {
      goto cleanup;
    }

    printf("%d\n", out);
  }

  status = EXIT_SUCCESS;

cleanup:
  queue_destroy(&queue);
  return status;
}
```

Expected output:

```text
Front: 10
10
20
```
