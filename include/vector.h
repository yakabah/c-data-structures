#ifndef VECTOR_H
#define VECTOR_H

#include <stdbool.h>
#include <stddef.h>

struct vector {
  void *data;
  size_t size;
  size_t capacity;
  size_t element_size;
};

/* Lifecycle */
int vector_init(struct vector *vec, size_t element_size);
void vector_destroy(struct vector *vec);

/* Queries */
size_t vector_size(const struct vector *vec);
size_t vector_capacity(const struct vector *vec);
bool vector_is_empty(const struct vector *vec);

/* Capacity management */
int vector_reserve(struct vector *vec, size_t capacity);
int vector_shrink_to_fit(struct vector *vec);

/* Element access */
int vector_get(const struct vector *vec, size_t index, void *out);
int vector_set(struct vector *vec, size_t index, const void *value);

/* Modifiers */
int vector_push_back(struct vector *vec, const void *value);
int vector_pop_back(struct vector *vec, void *out);
int vector_insert(struct vector *vec, size_t index, const void *value);
int vector_erase(struct vector *vec, size_t index);
void vector_clear(struct vector *vec);

#endif
