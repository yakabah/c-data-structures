# Vector

## 1. Overview

This is a generic dynamic array implementation written in C11 that stores fixed-size elements of the same type in contiguous memory.
It provides basic operations such as insertion, removal, element access, state queries, and capacity management.

## 2. Design

### Internal representation
```
struct vector
+--------------+
| data         |----+
| size = 3     |    |
| capacity = 5 |    |
| element_size |    |
|   = 4 bytes  |    |
+--------------+    |
                    v
                  +------+------+------+------+------+
                  |  10  |  20  |  30  |      |      |
                  +------+------+------+------+------+
Index:               0      1      2      3      4
                  |<--- size = 3 ---->|
                  |<-------- capacity = 5 ---------->|

                  |<--->|
                  4 bytes
```

- The elements are stored in contiguous memory.
- Each element has the same size and is copied by value.
- The vector keeps track of the number of elements, the capacity, and the size of each element.
- The allocated storage has a size of `capacity * element_size` bytes.
- The vector automatically grows its storage when an insertion would exceed its capacity.
- The initial capacity is zero.
- Automatic growth normally increases the capacity from zero to 4 or doubles the current capacity.
- The maximum representable capacity is `SIZE_MAX / element_size`.
- Automatic growth is capped at the maximum representable capacity.

### Invariants

An initialized vector maintains the following invariants:

- `element_size > 0`.
- `size <= capacity`.
- `capacity == 0` if and only if `data == NULL`.
- `capacity <= SIZE_MAX / element_size`.
- If `capacity > 0`, `data` points to allocated storage of `capacity * element_size` bytes.
- Valid element indices are in the range `[0, size)`.
- The range `[size, capacity)` represents unused storage.

### Ownership

- The vector owns its allocated storage.
- `vector_destroy()` releases the allocated storage.
- `vector_clear()` resets the size to zero without releasing the allocated storage.
- Copying the vector structure does not duplicate the underlying storage and must not be used to create another owner.
- The caller is responsible for managing resources referenced by stored elements.

## 3. Operations

| Operation | Description | Time |
| --- | --- | --- |
| `vector_init` | Initialize the vector. | O(1) |
| `vector_destroy` | Release the allocated storage. | O(1) |
| `vector_size` | Return the number of elements. | O(1) |
| `vector_capacity` | Return the capacity. | O(1) |
| `vector_is_empty` | Check whether the vector is empty. | O(1) |
| `vector_reserve` | Reserve storage for at least the specified capacity. | O(c) |
| `vector_shrink_to_fit` | Reduce the capacity to the current size. | O(n) |
| `vector_get` | Retrieve the element at the specified index. | O(1) |
| `vector_set` | Replace the element at the specified index. | O(1) |
| `vector_push_back` | Insert at the back. | O(1) amortized, O(n) worst case |
| `vector_pop_back` | Remove and retrieve the last element. | O(1) |
| `vector_insert` | Insert at the specified index. | O(n) |
| `vector_erase` | Remove the element at the specified index. | O(n) |
| `vector_clear` | Reset the size to zero. | O(1) |

Let `n` and `c` denote the size and capacity before the operation, respectively.
The element size is treated as a constant.
Time complexities are worst-case unless otherwise specified.
The amortized complexity of `vector_push_back()` assumes a sequence of consecutive calls starting from a newly initialized vector.

The storage requirement is linear in the current capacity.
All operations use O(1) auxiliary space, excluding allocator-internal storage and temporary storage used during reallocation.
The complexity analysis includes data copying during reallocation but excludes allocator overhead.

See [vector.h](../include/vector.h) for detailed API contracts.

## 4. Usage

```c
#include "vector.h"

#include <stdlib.h>

int main(void) {
  struct vector vec;
  if (vector_init(&vec, sizeof(int)) != 0) {
    return EXIT_FAILURE;
  }

  int a = 10;
  int b = 20;

  if (vector_push_back(&vec, &a) != 0 ||
      vector_push_back(&vec, &b) != 0) {
    vector_destroy(&vec);
    return EXIT_FAILURE;
  }

  int value;
  if (vector_get(&vec, 0, &value) != 0 || value != 10) {
    vector_destroy(&vec);
    return EXIT_FAILURE;
  }

  if (vector_pop_back(&vec, &value) != 0 || value != 20) {
    vector_destroy(&vec);
    return EXIT_FAILURE;
  }

  vector_destroy(&vec);
  return EXIT_SUCCESS;
}
```
