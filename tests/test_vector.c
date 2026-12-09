#include "vector.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static bool vector_is_reset(const struct vector *vec) {
  if (vec == NULL) {
    return false;
  }

  return vec->data == NULL && vec->size == 0 && vec->capacity == 0;
}

static bool test_vector_init(void) {
  bool all_passed = true;
  struct vector vec;

  bool passed = vector_init(&vec) == 0 && vector_is_reset(&vec);
  all_passed &= passed;

  if (passed) {
    printf("PASS: init_valid\n");
  } else {
    fprintf(stderr, "FAIL: init_valid\n");
  }

  passed = vector_init(NULL) == -1;
  all_passed &= passed;

  if (passed) {
    printf("PASS: init_null\n");
  } else {
    fprintf(stderr, "FAIL: init_null\n");
  }

  return all_passed;
}

static bool test_vector_destroy(void) {
  bool all_passed = true;
  struct vector vec = {
      .data = malloc(4 * sizeof(int)),
      .size = 1,
      .capacity = 4,
  };

  if (vec.data == NULL) {
    return false;
  }

  vec.data[0] = 42;

  struct vector initialized = (struct vector){0};

  vector_destroy(&initialized);
  bool passed = vector_is_reset(&initialized);
  all_passed &= passed;

  if (passed) {
    printf("PASS: destroy_empty\n");
  } else {
    fprintf(stderr, "FAIL: destroy_empty\n");
  }

  vector_destroy(&vec);
  passed = vector_is_reset(&vec);
  all_passed &= passed;

  if (passed) {
    printf("PASS: destroy_allocated\n");
  } else {
    fprintf(stderr, "FAIL: destroy_allocated\n");
  }

  vector_destroy(NULL);
  printf("PASS: destroy_null\n");

  vector_destroy(&vec);
  passed = vector_is_reset(&vec);
  all_passed &= passed;

  if (passed) {
    printf("PASS: destroy_twice\n");
  } else {
    fprintf(stderr, "FAIL: destroy_twice\n");
  }

  return all_passed;
}

int main(void) {
  bool passed = test_vector_init();
  passed &= test_vector_destroy();

  if (!passed) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
