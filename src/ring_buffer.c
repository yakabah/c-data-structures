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

static size_t advance_index(size_t index, size_t offset, size_t capacity) {
  assert(capacity > 0);
  assert(index < capacity);
  assert(offset <= capacity);

  size_t remaining = capacity - index;

  if (offset < remaining) {
    return index + offset;
  }

  return offset - remaining;
}

static unsigned char *element_at(const struct ring_buffer *buffer,
                                 size_t index) {
  assert(buffer != NULL);
  assert(buffer->data != NULL);
  assert(buffer->element_size > 0);
  assert(index < buffer->capacity);

  return buffer->data + index * buffer->element_size;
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

/* Modifiers */
int ring_buffer_push(struct ring_buffer *buffer, const void *value) {
  if (buffer == NULL || value == NULL || ring_buffer_is_full(buffer)) {
    return -1;
  }

  size_t tail = advance_index(buffer->head, buffer->size, buffer->capacity);
  unsigned char *address = element_at(buffer, tail);

  memcpy(address, value, buffer->element_size);

  buffer->size++;

  return 0;
}

int ring_buffer_pop(struct ring_buffer *buffer, void *out) {
  if (ring_buffer_is_empty(buffer)) {
    return -1;
  }

  if (out != NULL) {
    const unsigned char *address = element_at(buffer, buffer->head);
    memcpy(out, address, buffer->element_size);
  }

  buffer->head = advance_index(buffer->head, 1, buffer->capacity);
  buffer->size--;

  return 0;
}

void ring_buffer_clear(struct ring_buffer *buffer) {
  if (buffer == NULL) {
    return;
  }

  buffer->size = 0;
  buffer->head = 0;
}

/* Element access */
int ring_buffer_front(const struct ring_buffer *buffer, void *out) {
  if (out == NULL || ring_buffer_is_empty(buffer)) {
    return -1;
  }

  const unsigned char *address = element_at(buffer, buffer->head);
  memcpy(out, address, buffer->element_size);

  return 0;
}

int ring_buffer_back(const struct ring_buffer *buffer, void *out) {
  if (out == NULL || ring_buffer_is_empty(buffer)) {
    return -1;
  }

  size_t back = advance_index(buffer->head, buffer->size - 1, buffer->capacity);
  const unsigned char *address = element_at(buffer, back);
  memcpy(out, address, buffer->element_size);

  return 0;
}
