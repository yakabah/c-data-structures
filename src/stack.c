#include "stack.h"

#include "vector.h"

#include <stdbool.h>
#include <stddef.h>

/* Lifecycle */
int stack_init(struct stack *stack, size_t element_size) {
  if (stack == NULL) {
    return -1;
  }

  return vector_init(&stack->vec, element_size);
}

void stack_destroy(struct stack *stack) {
  if (stack == NULL) {
    return;
  }

  vector_destroy(&stack->vec);
}

/* Queries */
size_t stack_size(const struct stack *stack) {
  if (stack == NULL) {
    return 0;
  }

  return vector_size(&stack->vec);
}

bool stack_is_empty(const struct stack *stack) {
  if (stack == NULL) {
    return true;
  }

  return vector_is_empty(&stack->vec);
}

/* Element access */
int stack_peek(const struct stack *stack, void *out) {
  if (stack == NULL) {
    return -1;
  }

  size_t size = vector_size(&stack->vec);

  if (size == 0) {
    return -1;
  }

  return vector_get(&stack->vec, size - 1, out);
}

/* Modifiers */
int stack_push(struct stack *stack, const void *value) {
  if (stack == NULL) {
    return -1;
  }

  return vector_push_back(&stack->vec, value);
}

int stack_pop(struct stack *stack, void *out) {
  if (stack == NULL) {
    return -1;
  }

  return vector_pop_back(&stack->vec, out);
}

void stack_clear(struct stack *stack) {
  if (stack == NULL) {
    return;
  }

  vector_clear(&stack->vec);
}
