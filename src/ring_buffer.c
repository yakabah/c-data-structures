#include "ring_buffer.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Internal helpers */
static bool checked_mul_size(size_t a, size_t b, size_t *out) {
  assert(out != NULL);

  if (b != 0 && a > SIZE_MAX / b) {
    return false;
  }

  *out = a * b;
  return true;
}

/* Lifecycle */
int ring_buffer_init(struct ring_buffer *buffer, size_t capacity,
                     size_t element_size) {
  if (buffer == NULL || capacity == 0 || element_size == 0) {
    return -1;
  }

  size_t allocation_size;

  if (!checked_mul_size(capacity, element_size, &allocation_size)) {
    return -1;
  }

  unsigned char *data = malloc(allocation_size);

  if (data == NULL) {
    return -1;
  }

  *buffer = (struct ring_buffer){
      .data = data,
      .capacity = capacity,
      .element_size = element_size,
  };

  return 0;
}

void ring_buffer_destroy(struct ring_buffer *buffer) {
  if (buffer == NULL) {
    return;
  }

  free(buffer->data);
  *buffer = (struct ring_buffer){0};
}

/* Queries */
size_t ring_buffer_size(const struct ring_buffer *buffer) {
  if (buffer == NULL) {
    return 0;
  }

  return buffer->size;
}

size_t ring_buffer_capacity(const struct ring_buffer *buffer) {
  if (buffer == NULL) {
    return 0;
  }

  return buffer->capacity;
}

bool ring_buffer_is_empty(const struct ring_buffer *buffer) {
  return buffer == NULL || buffer->size == 0;
}

bool ring_buffer_is_full(const struct ring_buffer *buffer) {
  return buffer != NULL &&
         buffer->capacity > 0 &&
         buffer->size == buffer->capacity;
}
