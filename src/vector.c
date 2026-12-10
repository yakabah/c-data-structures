#include "vector.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define VECTOR_INITIAL_CAPACITY 4

/* Lifecycle */
int vector_init(struct vector *vec, size_t element_size) {
  if (vec == NULL || element_size == 0) {
    return -1;
  }

  *vec = (struct vector){.element_size = element_size};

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
  if (vec == NULL || vec->element_size == 0) {
    return -1;
  }

  if (capacity <= vec->capacity) {
    return 0;
  }

  if (capacity > SIZE_MAX / vec->element_size) {
    return -1;
  }

  void *new_data = realloc(vec->data, capacity * vec->element_size);

  if (new_data == NULL) {
    return -1;
  }

  vec->data = new_data;
  vec->capacity = capacity;

  return 0;
}

int vector_shrink_to_fit(struct vector *vec) {
  if (vec == NULL || vec->element_size == 0) {
    return -1;
  }

  if (vec->size == vec->capacity) {
    return 0;
  }

  if (vec->size == 0) {
    free(vec->data);
    vec->data = NULL;
    vec->capacity = 0;
    return 0;
  }

  void *new_data = realloc(vec->data, vec->size * vec->element_size);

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

  const size_t max_capacity = SIZE_MAX / vec->element_size;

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
int vector_get(const struct vector *vec, size_t index, void *out) {
  if (vec == NULL ||
      out == NULL ||
      vec->element_size == 0 ||
      index >= vec->size) {
    return -1;
  }

  size_t offset = index * vec->element_size;
  const unsigned char *src = (const unsigned char *)vec->data + offset;

  memcpy(out, src, vec->element_size);

  return 0;
}

int vector_set(struct vector *vec, size_t index, const void *value) {
  if (vec == NULL ||
      value == NULL ||
      vec->element_size == 0 ||
      index >= vec->size) {
    return -1;
  }

  size_t offset = index * vec->element_size;

  memcpy((unsigned char *)vec->data + offset, value, vec->element_size);

  return 0;
}

/* Modifiers */
int vector_push_back(struct vector *vec, const void *value) {
  if (vec == NULL || value == NULL || vec->element_size == 0) {
    return -1;
  }

  if (vector_ensure_space(vec) != 0) {
    return -1;
  }

  size_t offset = vec->size * vec->element_size;

  memcpy((unsigned char *)vec->data + offset, value, vec->element_size);
  vec->size++;

  return 0;
}

int vector_pop_back(struct vector *vec, void *out) {
  if (vec == NULL || out == NULL || vec->element_size == 0 || vec->size == 0) {
    return -1;
  }

  size_t offset = (vec->size - 1) * vec->element_size;
  memcpy(out, (const unsigned char *)vec->data + offset, vec->element_size);
  vec->size--;

  return 0;
}

int vector_insert(struct vector *vec, size_t index, const void *value) {
  if (vec == NULL ||
      value == NULL ||
      vec->element_size == 0 ||
      index > vec->size) {
    return -1;
  }

  if (vector_ensure_space(vec) != 0) {
    return -1;
  }

  unsigned char *data = vec->data;
  size_t offset = index * vec->element_size;
  size_t move_bytes = (vec->size - index) * vec->element_size;

  if (index < vec->size) {
    memmove(data + offset + vec->element_size, data + offset, move_bytes);
  }

  memcpy(data + offset, value, vec->element_size);
  vec->size++;

  return 0;
}

int vector_erase(struct vector *vec, size_t index) {
  if (vec == NULL || vec->element_size == 0 || index >= vec->size) {
    return -1;
  }

  unsigned char *data = vec->data;
  size_t offset = index * vec->element_size;
  size_t move_bytes = (vec->size - index - 1) * vec->element_size;

  if (index < vec->size - 1) {
    memmove(data + offset, data + offset + vec->element_size, move_bytes);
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
