#include "vector.h"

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
