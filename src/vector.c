#include "vector.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define VECTOR_INITIAL_CAPACITY 4

/* Lifecycle */
int vector_init(struct vector *vec) {
  if (vec == NULL) {
    return -1;
  }

  *vec = (struct vector){0};

  return 0;
}

void vector_destroy(struct vector *vec) {
  if (vec == NULL) {
    return;
  }

  free(vec->data);
  *vec = (struct vector){0};
}

/* Queries */
size_t vector_size(const struct vector *vec) {
  if (vec == NULL) {
    return 0;
  }

  return vec->size;
}

size_t vector_capacity(const struct vector *vec) {
  if (vec == NULL) {
    return 0;
  }

  return vec->capacity;
}

bool vector_is_empty(const struct vector *vec) {
  if (vec == NULL) {
    return true;
  }

  return vec->size == 0;
}

/* Capacity management */
int vector_reserve(struct vector *vec, size_t capacity) {
  if (vec == NULL) {
    return -1;
  }

  if (capacity <= vec->capacity) {
    return 0;
  }

  if (capacity > SIZE_MAX / sizeof(*vec->data)) {
    return -1;
  }

  int *new_data = realloc(vec->data, capacity * sizeof(*vec->data));

  if (new_data == NULL) {
    return -1;
  }

  vec->data = new_data;
  vec->capacity = capacity;

  return 0;
}

int vector_shrink_to_fit(struct vector *vec) {
  if (vec == NULL) {
    return -1;
  }

  if (vec->size == vec->capacity) {
    return 0;
  }

  if (vec->size == 0) {
    vector_destroy(vec);
    return 0;
  }

  int *new_data = realloc(vec->data, vec->size * sizeof(*vec->data));

  if (new_data == NULL) {
    return -1;
  }

  vec->data = new_data;
  vec->capacity = vec->size;

  return 0;
}

static int vector_ensure_space(struct vector *vec) {
  if (vec->size < vec->capacity) {
    return 0;
  }

  const size_t max_capacity = SIZE_MAX / sizeof(*vec->data);

  if (vec->capacity == max_capacity) {
    return -1;
  }

  size_t new_capacity;

  if (vec->capacity == 0) {
    new_capacity = max_capacity < VECTOR_INITIAL_CAPACITY
                       ? max_capacity
                       : VECTOR_INITIAL_CAPACITY;
  } else if (vec->capacity > max_capacity / 2) {
    new_capacity = max_capacity;
  } else {
    new_capacity = 2 * vec->capacity;
  }

  return vector_reserve(vec, new_capacity);
}

/* Element access */
int vector_get(const struct vector *vec, size_t index, int *out) {
  if (vec == NULL || out == NULL) {
    return -1;
  }

  if (index >= vec->size) {
    return -1;
  }

  *out = vec->data[index];

  return 0;
}

int vector_set(struct vector *vec, size_t index, int value) {
  if (vec == NULL) {
    return -1;
  }

  if (index >= vec->size) {
    return -1;
  }

  vec->data[index] = value;

  return 0;
}

/* Modifiers */
int vector_push_back(struct vector *vec, int value) {
  if (vec == NULL) {
    return -1;
  }

  if (vector_ensure_space(vec) != 0) {
    return -1;
  }

  vec->data[vec->size] = value;
  vec->size++;

  return 0;
}

int vector_pop_back(struct vector *vec, int *out) {
  if (vec == NULL || out == NULL) {
    return -1;
  }

  if (vec->size == 0) {
    return -1;
  }

  *out = vec->data[vec->size - 1];
  vec->size--;

  return 0;
}

int vector_insert(struct vector *vec, size_t index, int value) {
  if (vec == NULL) {
    return -1;
  }

  if (index > vec->size) {
    return -1;
  }

  if (vector_ensure_space(vec) != 0) {
    return -1;
  }

  if (index < vec->size) {
    memmove(vec->data + index + 1, vec->data + index,
            (vec->size - index) * sizeof(*vec->data));
  }

  vec->data[index] = value;
  vec->size++;

  return 0;
}

int vector_erase(struct vector *vec, size_t index) {
  if (vec == NULL) {
    return -1;
  }

  if (index >= vec->size) {
    return -1;
  }

  if (index < vec->size - 1) {
    memmove(vec->data + index, vec->data + index + 1,
            (vec->size - index - 1) * sizeof(*vec->data));
  }

  vec->size--;

  return 0;
}

void vector_clear(struct vector *vec) {
  if (vec == NULL) {
    return;
  }

  vec->size = 0;
}
