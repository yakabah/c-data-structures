#ifndef VECTOR_H
#define VECTOR_H

#include <stdbool.h>
#include <stddef.h>

struct vector {
  int *data;
  size_t size;
  size_t capacity;
};

/* Lifecycle */
int vector_init(struct vector *vec);
void vector_destroy(struct vector *vec);

/* Queries */
size_t vector_size(const struct vector *vec);
size_t vector_capacity(const struct vector *vec);
bool vector_is_empty(const struct vector *vec);

/* Capacity management */
int vector_reserve(struct vector *vec, size_t capacity);
int vector_shrink_to_fit(struct vector *vec);

/* Element access */
int vector_get(const struct vector *vec, size_t index, int *out);
int vector_set(struct vector *vec, size_t index, int value);

/* Modifiers */
int vector_push_back(struct vector *vec, int value);
int vector_pop_back(struct vector *vec, int *out);
int vector_insert(struct vector *vec, size_t index, int value);
int vector_erase(struct vector *vec, size_t index);
void vector_clear(struct vector *vec);

#endif
