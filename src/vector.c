#include "vector.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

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
