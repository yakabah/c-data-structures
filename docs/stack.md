# Stack

Version: v0.1

## 1. Overview

A generic stack implementation written in C11.

The stack structure follows the Last In, First Out (LIFO) principle.

Each stack stores elements of the same type and fixed size.
The element size is specified at initialization, and elements are copied by value.

A vector is used as the underlying data structure.

It provides push, pop, and peek operations, as well as state queries and clearing.

## 2. Design

### Internal representation

- The stack internally owns a vector.
- The top element of the stack corresponds to the last element of the vector.
- `push` appends an element at the back of the vector.
- `pop` removes and retrieves the last element of the vector.
- `peek` retrieves the last element of the vector without removing it.
- Memory allocation and capacity management are delegated to the vector.
- The stack API does not provide access to an arbitrary index.
- Using the back of the vector as the top of the stack avoids shifting existing elements during push and pop operations.

See [Vector](vector.md) for details about the underlying implementation.

### Invariants

For an initialized stack:

- The underlying vector satisfies its own invariants.
- The stack size equals the vector size.
- The stack is empty if and only if the vector is empty.
- If the stack is not empty, its top element is the last element of the vector.

### Ownership

- The stack owns its allocated storage through the underlying vector.
- Elements are copied by value.
- For pointer elements, only the pointer values are copied.
  The objects they point to are not copied.
- The caller is responsible for managing resources referenced by stored elements.
- Copying the stack structure does not duplicate the underlying storage and must not be used to create another owner.

## 3. Operations

| Operation | Description | Time |
| --- | --- | --- |
| `stack_init` | Initialize the stack. | O(1) |
| `stack_destroy` | Release the allocated storage. | O(1) |
| `stack_size` | Return the number of elements. | O(1) |
| `stack_is_empty` | Check whether the stack is empty. | O(1) |
| `stack_peek` | Retrieve the top element without removing it. | O(1) |
| `stack_push` | Push a copy of an element onto the stack. | O(1) amortized, O(n) worst case |
| `stack_pop` | Remove and retrieve the top element. | O(1) |
| `stack_clear` | Remove all elements while retaining allocated storage. | O(1) |

Let `n` denote the size before the operation.
The element size is treated as a constant.
Time complexities are worst-case unless otherwise specified.
The amortized complexity of `stack_push()` assumes a sequence of consecutive calls starting from a newly initialized stack.

The storage requirement is linear in the current capacity.
All operations use O(1) auxiliary space,
excluding allocator-internal storage and temporary storage used during reallocation.
The complexity analysis includes data copying during reallocation but excludes allocator overhead.

See [stack.h](../include/stack.h) for detailed API contracts.

## 4. Usage

```c
#include "stack.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    return EXIT_FAILURE;
  }

  int status = EXIT_FAILURE;

  if (stack_push(&stack, &(int){10}) != 0 ||
      stack_push(&stack, &(int){20}) != 0 ||
      stack_push(&stack, &(int){30}) != 0) {
    goto cleanup;
  }

  int out = 0;

  if (stack_peek(&stack, &out) != 0 || out != 30) {
    goto cleanup;
  }

  printf("Top: %d\n", out);

  while (!stack_is_empty(&stack)) {
    if (stack_pop(&stack, &out) != 0) {
      goto cleanup;
    }

    printf("%d\n", out);
  }

  status = EXIT_SUCCESS;

cleanup:
  stack_destroy(&stack);
  return status;
}
```

Expected output:

```text
Top: 30
30
20
10
```
