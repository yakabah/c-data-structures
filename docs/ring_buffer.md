# Ring Buffer

Version: v0.1

## 1. Overview

A generic fixed-capacity ring buffer implementation written in C11.

A ring buffer (circular buffer) stores elements in FIFO (first-in, first-out)
order and reuses storage by wrapping around the end of the underlying array.

Each ring buffer stores elements of the same type and fixed size.
The capacity and element size are specified at initialization, and elements
are copied by value.

All storage is allocated at initialization.
No additional memory allocation is required for insertion or removal.

Insertion into a full ring buffer fails without overwriting existing elements.

## 2. Design

### Internal representation

- Elements are stored in a contiguous block of memory.
- The allocated storage has a size of `capacity * element_size` bytes.
- `capacity` is the maximum number of elements the ring buffer can hold.
- `size` is the current number of elements.
- `head` is the physical index of the front element when the buffer is non-empty.
- `element_size` is the size of each element in bytes.

The ring buffer uses a count-based representation to distinguish between
empty and full states, allowing all allocated slots to be used.

The physical index of an element at logical index `i` is calculated as
`(head + i) % capacity`.

The following example shows a ring buffer with `capacity = 8`, `size = 5`,
and `head = 6`.

| Physical index | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Element | C | D | E | — | — | — | A | B |
| Logical index | 2 | 3 | 4 | — | — | — | 0 | 1 |

The logical order of the elements is `A -> B -> C -> D -> E`.

The tail index is derived from `head` and `size` using
`(head + size) % capacity` and is not stored separately.
When the ring buffer is not full, this index indicates the next insertion position.

The implementation avoids integer overflow when calculating circular indices.

### Invariants

For an initialized ring buffer:

- `data` is non-NULL.
- `capacity > 0`.
- `element_size > 0`.
- `size <= capacity`.
- `head < capacity`.
- `capacity * element_size` is representable as a `size_t` value.
- The ring buffer is empty if and only if `size == 0`.
- The ring buffer is full if and only if `size == capacity`.
- The capacity and element size remain unchanged until destruction.

An empty ring buffer does not necessarily have `head == 0`.

### Ownership

- The ring buffer owns its allocated storage.
- The caller is responsible for destroying the ring buffer after use.
- Elements are copied by value.
- Pointers are copied by value, and the objects they reference are not copied.
  The ring buffer does not take ownership of the referenced objects.
- The caller is responsible for managing resources referenced by stored
  elements.
- Clearing the ring buffer retains the allocated storage.
- Destroying the ring buffer releases the allocated storage.
- Copying the ring buffer structure must not be used to create another owner
  of the same storage.

## 3. Operations

| Operation | Description | Time |
| --- | --- | --- |
| `ring_buffer_init` | Initializes an empty ring buffer. | O(1)* |
| `ring_buffer_destroy` | Releases the allocated storage and resets the ring buffer. | O(1)* |
| `ring_buffer_size` | Returns the number of elements. | O(1) |
| `ring_buffer_capacity` | Returns the maximum number of elements. | O(1) |
| `ring_buffer_is_empty` | Checks whether the ring buffer is empty. | O(1) |
| `ring_buffer_is_full` | Checks whether the ring buffer is full. | O(1) |
| `ring_buffer_push` | Inserts an element at the back. | O(s) |
| `ring_buffer_pop` | Removes the front element and optionally copies it to the output object. | O(s) |
| `ring_buffer_clear` | Removes all elements while retaining the allocated storage. | O(1) |
| `ring_buffer_front` | Copies the front element without removing it. | O(s) |
| `ring_buffer_back` | Copies the back element without removing it. | O(s) |

`s` is the element size in bytes.
For a fixed element size, O(s) reduces to O(1).

\* Excludes the cost of memory allocation and deallocation.

`ring_buffer_pop` takes O(1) time when `out` is NULL.

The allocated storage requires `capacity * element_size` bytes.

See [ring_buffer.h](../include/ring_buffer.h) for the complete API contract.

## 4. Usage

The following example demonstrates how a ring buffer reuses a slot
after removing the front element while preserving FIFO order.

```c
#include "ring_buffer.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 3, sizeof(int)) != 0) {
    return EXIT_FAILURE;
  }

  int status = EXIT_FAILURE;
  if (ring_buffer_push(&buffer, &(int){10}) != 0 ||
      ring_buffer_push(&buffer, &(int){20}) != 0 ||
      ring_buffer_push(&buffer, &(int){30}) != 0) {
    goto cleanup;
  }

  /* Discard 10 and reuse its slot for 40. */
  if (ring_buffer_pop(&buffer, NULL) != 0 ||
      ring_buffer_push(&buffer, &(int){40}) != 0) {
    goto cleanup;
  }

  while (!ring_buffer_is_empty(&buffer)) {
    int value;
    if (ring_buffer_pop(&buffer, &value) != 0) {
      goto cleanup;
    }
    printf("%d\n", value);
  }

  status = EXIT_SUCCESS;

cleanup:
  ring_buffer_destroy(&buffer);
  return status;
}
```

Expected output:

```text
20
30
40
```
