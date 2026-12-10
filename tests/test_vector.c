#include "vector.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool vector_is_reset(const struct vector *vec) {
  if (vec == NULL) {
    return false;
  }

  return vec->data == NULL &&
         vec->size == 0 &&
         vec->capacity == 0 &&
         vec->element_size == 0;
}

static bool vector_is_initialized_empty(const struct vector *vec,
                                        size_t element_size) {
  if (vec == NULL || element_size == 0) {
    return false;
  }

  return vec->data == NULL &&
         vec->size == 0 &&
         vec->capacity == 0 &&
         vec->element_size == element_size;
}

static bool test_vector_init(void) {
  bool all_passed = true;
  struct vector vec = {0};

  bool passed = vector_init(&vec, sizeof(int)) == 0 &&
                vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;

  if (passed) {
    printf("PASS: init_valid\n");
  } else {
    fprintf(stderr, "FAIL: init_valid\n");
  }

  passed = vector_init(&vec, 0) == -1 &&
           vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;

  if (passed) {
    printf("PASS: init_zero_element_size\n");
  } else {
    fprintf(stderr, "FAIL: init_zero_element_size\n");
  }

  passed = vector_init(NULL, sizeof(int)) == -1;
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
      .element_size = sizeof(int),
  };

  if (vec.data == NULL) {
    return false;
  }

  memcpy(vec.data, &(int){42}, sizeof(int));

  struct vector initialized;
  if (vector_init(&initialized, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_empty_setup\n");
    vector_destroy(&vec);
    return false;
  }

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

static bool test_vector_reserve(void) {
  bool all_passed = true;

  struct vector vec = {0};
  struct vector uninitialized = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: reserve_setup\n");
    vector_destroy(&vec);
    return false;
  }

  int ret = vector_reserve(&vec, 0);
  bool passed = ret == 0 && vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;

  if (passed) {
    printf("PASS: reserve_zero\n");
  } else {
    fprintf(stderr, "FAIL: reserve_zero\n");
    goto cleanup;
  }

  passed = vector_reserve(&uninitialized, 4) == -1 &&
           vector_is_reset(&uninitialized);
  all_passed &= passed;

  if (passed) {
    printf("PASS: reserve_uninitialized\n");
  } else {
    fprintf(stderr, "FAIL: reserve_uninitialized\n");
    goto cleanup;
  }

  size_t capacity = 4;
  ret = vector_reserve(&vec, capacity);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 0 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int);
  all_passed &= passed;

  if (passed) {
    ((int *)vec.data)[3] = 42;
    printf("PASS: reserve_init\n");
  } else {
    fprintf(stderr, "FAIL: reserve_init\n");
    goto cleanup;
  }

  ((int *)vec.data)[0] = 10;
  ((int *)vec.data)[1] = 20;
  vec.size = 2;
  capacity = 8;
  ret = vector_reserve(&vec, capacity);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 8 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20;
  all_passed &= passed;

  if (passed) {
    ((int *)vec.data)[7] = 52;
    printf("PASS: reserve_grow\n");
  } else {
    fprintf(stderr, "FAIL: reserve_grow\n");
    goto cleanup;
  }

  uintptr_t original_address = (uintptr_t)vec.data;
  ret = vector_reserve(&vec, vec.capacity);
  passed = ret == 0 &&
           (uintptr_t)vec.data == original_address &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 8 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20;
  all_passed &= passed;

  if (passed) {
    printf("PASS: reserve_same\n");
  } else {
    fprintf(stderr, "FAIL: reserve_same\n");
    goto cleanup;
  }

  capacity = 2;
  ret = vector_reserve(&vec, capacity);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 8 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20;
  all_passed &= passed;

  if (passed) {
    printf("PASS: reserve_smaller\n");
  } else {
    fprintf(stderr, "FAIL: reserve_smaller\n");
    goto cleanup;
  }

  size_t overflow_capacity = SIZE_MAX / vec.element_size + 1;
  ret = vector_reserve(&vec, overflow_capacity);
  passed = ret == -1 &&
           (uintptr_t)vec.data == original_address &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 8 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20;
  all_passed &= passed;

  if (passed) {
    printf("PASS: reserve_overflow\n");
  } else {
    fprintf(stderr, "FAIL: reserve_overflow\n");
    goto cleanup;
  }

  ret = vector_reserve(NULL, 4);
  passed = ret == -1;
  all_passed &= passed;

  if (passed) {
    printf("PASS: reserve_null\n");
  } else {
    fprintf(stderr, "FAIL: reserve_null\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  vector_destroy(&uninitialized);
  return all_passed;
}

static bool test_vector_shrink_to_fit(void) {
  bool all_passed = true;
  int ret = vector_shrink_to_fit(NULL);
  bool passed = ret == -1;
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_null\n");
  } else {
    fprintf(stderr, "FAIL: shrink_null\n");
  }

  struct vector uninitialized = {0};
  ret = vector_shrink_to_fit(&uninitialized);
  passed = ret == -1 && vector_is_reset(&uninitialized);
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_uninitialized\n");
  } else {
    fprintf(stderr, "FAIL: shrink_uninitialized\n");
    vector_destroy(&uninitialized);
    return false;
  }

  struct vector vec = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: shrink_setup\n");
    vector_destroy(&vec);
    return false;
  }

  ret = vector_shrink_to_fit(&vec);
  passed = ret == 0 && vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_empty\n");
  } else {
    fprintf(stderr, "FAIL: shrink_empty\n");
    goto cleanup;
  }

  if (vector_reserve(&vec, 8) != 0) {
    fprintf(stderr, "FAIL: shrink_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ((int *)vec.data)[0] = 10;
  ((int *)vec.data)[1] = 20;
  vec.size = 2;

  ret = vector_shrink_to_fit(&vec);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 2 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20;
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_normal\n");
  } else {
    fprintf(stderr, "FAIL: shrink_normal\n");
    goto cleanup;
  }

  uintptr_t original_address = (uintptr_t)(void *)vec.data;
  ret = vector_shrink_to_fit(&vec);
  passed = ret == 0 &&
           vec.data != NULL &&
           (uintptr_t)(void *)vec.data == original_address &&
           vec.size == 2 &&
           vec.capacity == 2 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20;
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_same\n");
  } else {
    fprintf(stderr, "FAIL: shrink_same\n");
    goto cleanup;
  }

  vec.size = 0;
  ret = vector_shrink_to_fit(&vec);
  passed = ret == 0 && vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_zero\n");
  } else {
    fprintf(stderr, "FAIL: shrink_zero\n");
    goto cleanup;
  }

  if (vector_push_back(&vec, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: shrink_empty_reuse_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ret = vector_shrink_to_fit(&vec);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 1 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 42;
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_empty_reuse\n");
  } else {
    fprintf(stderr, "FAIL: shrink_empty_reuse\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  vector_destroy(&uninitialized);
  return all_passed;
}

static bool test_vector_queries(void) {
  bool all_passed = true;
  struct vector vec = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: queries_setup\n");
    return false;
  }

  bool passed = vector_size(NULL) == 0 &&
                vector_capacity(NULL) == 0 &&
                vector_is_empty(NULL);
  all_passed &= passed;
  if (passed) {
    printf("PASS: queries_null\n");
  } else {
    fprintf(stderr, "FAIL: queries_null\n");
  }

  passed = vector_size(&vec) == 0 &&
           vector_capacity(&vec) == 0 &&
           vector_is_empty(&vec);
  all_passed &= passed;
  if (passed) {
    printf("PASS: queries_empty\n");
  } else {
    fprintf(stderr, "FAIL: queries_empty\n");
    goto cleanup;
  }

  if (vector_reserve(&vec, 4) != 0) {
    fprintf(stderr, "FAIL: queries_setup\n");
    all_passed = false;
    goto cleanup;
  }

  passed = vector_size(&vec) == 0 &&
           vector_capacity(&vec) == 4 &&
           vector_is_empty(&vec);
  all_passed &= passed;
  if (passed) {
    printf("PASS: queries_reserved\n");
  } else {
    fprintf(stderr, "FAIL: queries_reserved\n");
    goto cleanup;
  }

  ((int *)vec.data)[0] = 10;
  ((int *)vec.data)[1] = 20;
  vec.size = 2;

  passed = vector_size(&vec) == 2 &&
           vector_capacity(&vec) == 4 &&
           !vector_is_empty(&vec);
  all_passed &= passed;
  if (passed) {
    printf("PASS: queries_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: queries_nonempty\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_get(void) {
  bool all_passed = true;
  struct vector vec = {0};
  struct vector uninitialized = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: get_setup\n");
    return false;
  }

  size_t index = 0;
  int out = -999;
  int ret = vector_get(NULL, index, &out);
  bool passed = ret == -1 && out == -999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_null_vector\n");
  } else {
    fprintf(stderr, "FAIL: get_null_vector\n");
  }

  index = 0;
  out = -999;
  ret = vector_get(&uninitialized, index, &out);
  passed = ret == -1 && vector_is_reset(&uninitialized) && out == -999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_uninitialized\n");
  } else {
    fprintf(stderr, "FAIL: get_uninitialized\n");
  }

  index = 0;
  out = -999;
  ret = vector_get(&vec, index, &out);
  passed = ret == -1 &&
           out == -999 &&
           vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_empty\n");
  } else {
    fprintf(stderr, "FAIL: get_empty\n");
    goto cleanup;
  }

  size_t size = 3;
  size_t capacity = 4;
  if (vector_reserve(&vec, capacity) != 0 || vec.data == NULL) {
    fprintf(stderr, "FAIL: get_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ((int *)vec.data)[0] = 10;
  ((int *)vec.data)[1] = 20;
  ((int *)vec.data)[2] = 30;
  ((int *)vec.data)[3] = 40;
  vec.size = size;

  index = 2;
  out = -999;
  ret = vector_get(&vec, index, &out);
  passed = ret == 0 && out == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_valid\n");
  } else {
    fprintf(stderr, "FAIL: get_valid\n");
    goto cleanup;
  }

  index = 3;
  out = -999;
  ret = vector_get(&vec, index, &out);
  passed = ret == -1 && out == -999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: get_out_of_range\n");
    goto cleanup;
  }

  index = 1;
  ret = vector_get(&vec, index, NULL);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_null_out\n");
  } else {
    fprintf(stderr, "FAIL: get_null_out\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_set(void) {
  bool all_passed = true;
  struct vector vec = {0};
  struct vector uninitialized = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: set_setup\n");
    return false;
  }

  size_t index = 0;
  int value = 0;
  int ret = vector_set(NULL, index, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_null_vector\n");
  } else {
    fprintf(stderr, "FAIL: set_null_vector\n");
  }

  index = 0;
  value = 10;
  ret = vector_set(&uninitialized, index, &value);
  passed = ret == -1 && vector_is_reset(&uninitialized);
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_uninitialized\n");
  } else {
    fprintf(stderr, "FAIL: set_uninitialized\n");
  }

  index = 0;
  value = 0;
  ret = vector_set(&vec, index, &value);
  passed = ret == -1 && vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_empty\n");
  } else {
    fprintf(stderr, "FAIL: set_empty\n");
    goto cleanup;
  }

  size_t capacity = 4;
  if (vector_reserve(&vec, capacity) != 0 || vec.data == NULL) {
    fprintf(stderr, "FAIL: set_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ((int *)vec.data)[0] = 10;
  ((int *)vec.data)[1] = 20;
  ((int *)vec.data)[2] = 30;
  ((int *)vec.data)[3] = 40;
  vec.size = 3;

  index = 1;
  value = 99;
  ret = vector_set(&vec, index, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 99 &&
           ((int *)vec.data)[2] == 30 &&
           ((int *)vec.data)[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_valid\n");
  } else {
    fprintf(stderr, "FAIL: set_valid\n");
    goto cleanup;
  }

  index = 0;
  ret = vector_set(&vec, index, NULL);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 99 &&
           ((int *)vec.data)[2] == 30 &&
           ((int *)vec.data)[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_null_value\n");
  } else {
    fprintf(stderr, "FAIL: set_null_value\n");
    goto cleanup;
  }

  index = 3;
  value = 99;
  ret = vector_set(&vec, index, &value);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 99 &&
           ((int *)vec.data)[2] == 30 &&
           ((int *)vec.data)[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: set_out_of_range\n");
  }

cleanup:
  vector_destroy(&vec);
  vector_destroy(&uninitialized);
  return all_passed;
}

static bool test_vector_push_back(void) {
  bool all_passed = true;
  struct vector vec = {0};
  struct vector uninitialized = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_setup\n");
    return false;
  }

  int value = 10;
  int ret = vector_push_back(NULL, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_null_vector\n");
  } else {
    fprintf(stderr, "FAIL: push_null_vector\n");
  }

  value = 10;
  ret = vector_push_back(&uninitialized, &value);
  passed = ret == -1 && vector_is_reset(&uninitialized);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_uninitialized\n");
  } else {
    fprintf(stderr, "FAIL: push_uninitialized\n");
  }

  ret = vector_push_back(&vec, NULL);
  passed = ret == -1 && vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_null_value\n");
  } else {
    fprintf(stderr, "FAIL: push_null_value\n");
    goto cleanup;
  }

  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_first\n");
  } else {
    fprintf(stderr, "FAIL: push_first\n");
    goto cleanup;
  }

  value = 20;
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_with_space\n");
  } else {
    fprintf(stderr, "FAIL: push_with_space\n");
    goto cleanup;
  }

  if (vector_push_back(&vec, &(int){30}) != 0 ||
      vector_push_back(&vec, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: push_grow_setup\n");
    all_passed = false;
    goto cleanup;
  }

  value = 50;
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 5 &&
           vec.capacity == 8 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20 &&
           ((int *)vec.data)[2] == 30 &&
           ((int *)vec.data)[3] == 40 &&
           ((int *)vec.data)[4] == 50;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_grow\n");
  } else {
    fprintf(stderr, "FAIL: push_grow\n");
    goto cleanup;
  }

  vector_destroy(&vec);
  if (vector_init(&vec, sizeof(int)) != 0 ||
      vector_reserve(&vec, 3) != 0 ||
      vector_push_back(&vec, &(int){10}) != 0 ||
      vector_push_back(&vec, &(int){20}) != 0 ||
      vector_push_back(&vec, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: push_grow_non_power_of_two_setup\n");
    all_passed = false;
    goto cleanup;
  }

  value = 40;
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 6 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20 &&
           ((int *)vec.data)[2] == 30 &&
           ((int *)vec.data)[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_grow_non_power_of_two\n");
  } else {
    fprintf(stderr, "FAIL: push_grow_non_power_of_two\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  vector_destroy(&uninitialized);
  return all_passed;
}

static bool test_vector_pop_back(void) {
  bool all_passed = true;

  struct vector vec = {0};
  struct vector uninitialized = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_setup\n");
    return false;
  }

  int out = -99;
  int ret = vector_pop_back(NULL, &out);
  bool passed = ret == -1 && out == -99;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_null_vector\n");
  } else {
    fprintf(stderr, "FAIL: pop_null_vector\n");
  }

  out = -99;
  ret = vector_pop_back(&uninitialized, &out);
  passed = ret == -1 && vector_is_reset(&uninitialized) && out == -99;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_uninitialized\n");
  } else {
    fprintf(stderr, "FAIL: pop_uninitialized\n");
  }

  out = -99;
  ret = vector_pop_back(&vec, &out);
  passed =
      ret == -1 && vector_is_initialized_empty(&vec, sizeof(int)) && out == -99;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_empty\n");
  } else {
    fprintf(stderr, "FAIL: pop_empty\n");
    goto cleanup;
  }

  if (vector_reserve(&vec, 2) != 0 ||
      vector_push_back(&vec, &(int){10}) != 0 ||
      vector_push_back(&vec, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: pop_null_out_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ret = vector_pop_back(&vec, NULL);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 2 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_null_out\n");
  } else {
    fprintf(stderr, "FAIL: pop_null_out\n");
    goto cleanup;
  }

  ret = vector_pop_back(&vec, &out);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 2 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           out == 20;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_valid\n");
  } else {
    fprintf(stderr, "FAIL: pop_valid\n");
    goto cleanup;
  }

  ret = vector_pop_back(&vec, &out);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 0 &&
           vec.capacity == 2 &&
           vec.element_size == sizeof(int) &&
           out == 10;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_last\n");
  } else {
    fprintf(stderr, "FAIL: pop_last\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  vector_destroy(&uninitialized);
  return all_passed;
}

static int vector_prepare(struct vector *vec, const int *values, size_t count,
                          size_t capacity) {
  if (vec == NULL || (values == NULL && count != 0) || count > capacity) {
    return -1;
  }

  vector_destroy(vec);

  if (vector_init(vec, sizeof(int)) != 0) {
    return -1;
  }

  if (vector_reserve(vec, capacity) != 0) {
    return -1;
  }

  for (size_t i = 0; i < count; i++) {
    if (vector_push_back(vec, &values[i]) != 0) {
      return -1;
    }
  }

  return 0;
}

static bool test_vector_insert(void) {
  bool all_passed = true;
  struct vector vec = {0};
  struct vector uninitialized = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: insert_setup\n");
    return false;
  }

  size_t index = 0;
  int value = 10;
  int ret = vector_insert(NULL, index, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_null_vector\n");
  } else {
    fprintf(stderr, "FAIL: insert_null_vector\n");
    goto cleanup;
  }

  index = 0;
  value = 10;
  ret = vector_insert(&uninitialized, index, &value);
  passed = ret == -1 && vector_is_reset(&uninitialized);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_uninitialized\n");
  } else {
    fprintf(stderr, "FAIL: insert_uninitialized\n");
    goto cleanup;
  }

  index = 0;
  value = 10;
  ret = vector_insert(&vec, index, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_empty\n");
  } else {
    fprintf(stderr, "FAIL: insert_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30};

  if (vector_prepare(&vec, values, 3, 4) != 0) {
    fprintf(stderr, "FAIL: insert_front_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 0;
  value = 99;
  ret = vector_insert(&vec, index, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 99 &&
           ((int *)vec.data)[1] == 10 &&
           ((int *)vec.data)[2] == 20 &&
           ((int *)vec.data)[3] == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_front\n");
  } else {
    fprintf(stderr, "FAIL: insert_front\n");
    goto cleanup;
  }

  if (vector_prepare(&vec, values, 3, 4) != 0) {
    fprintf(stderr, "FAIL: insert_middle_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 1;
  value = 99;
  ret = vector_insert(&vec, index, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 99 &&
           ((int *)vec.data)[2] == 20 &&
           ((int *)vec.data)[3] == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_middle\n");
  } else {
    fprintf(stderr, "FAIL: insert_middle\n");
    goto cleanup;
  }

  if (vector_prepare(&vec, values, 3, 4) != 0) {
    fprintf(stderr, "FAIL: insert_back_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 3;
  value = 99;
  ret = vector_insert(&vec, index, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20 &&
           ((int *)vec.data)[2] == 30 &&
           ((int *)vec.data)[3] == 99;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_back\n");
  } else {
    fprintf(stderr, "FAIL: insert_back\n");
    goto cleanup;
  }

  const int grow_values[] = {10, 20, 30, 40};

  if (vector_prepare(&vec, grow_values, 4, 4) != 0) {
    fprintf(stderr, "FAIL: insert_null_value_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 0;
  ret = vector_insert(&vec, index, NULL);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20 &&
           ((int *)vec.data)[2] == 30 &&
           ((int *)vec.data)[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_null_value\n");
  } else {
    fprintf(stderr, "FAIL: insert_null_value\n");
    goto cleanup;
  }

  if (vector_prepare(&vec, grow_values, 4, 4) != 0) {
    fprintf(stderr, "FAIL: insert_grow_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 1;
  value = 99;
  ret = vector_insert(&vec, index, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 5 &&
           vec.capacity == 8 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 99 &&
           ((int *)vec.data)[2] == 20 &&
           ((int *)vec.data)[3] == 30 &&
           ((int *)vec.data)[4] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_grow\n");
  } else {
    fprintf(stderr, "FAIL: insert_grow\n");
    goto cleanup;
  }

  if (vector_prepare(&vec, grow_values, 4, 4) != 0) {
    fprintf(stderr, "FAIL: insert_out_of_range_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 5;
  value = 99;
  ret = vector_insert(&vec, index, &value);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 20 &&
           ((int *)vec.data)[2] == 30 &&
           ((int *)vec.data)[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: insert_out_of_range\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  vector_destroy(&uninitialized);
  return all_passed;
}

static bool test_vector_erase(void) {
  bool all_passed = true;
  struct vector vec = {0};
  struct vector uninitialized = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: erase_setup\n");
    return false;
  }

  size_t index = 0;
  int ret = vector_erase(NULL, index);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_null\n");
  } else {
    fprintf(stderr, "FAIL: erase_null\n");
    goto cleanup;
  }

  index = 0;
  ret = vector_erase(&uninitialized, index);
  passed = ret == -1 && vector_is_reset(&uninitialized);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_uninitialized\n");
  } else {
    fprintf(stderr, "FAIL: erase_uninitialized\n");
    goto cleanup;
  }

  index = 0;
  ret = vector_erase(&vec, index);
  passed = ret == -1 && vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_empty\n");
  } else {
    fprintf(stderr, "FAIL: erase_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30, 40};

  if (vector_prepare(&vec, values, 4, 4) != 0) {
    fprintf(stderr, "FAIL: erase_middle_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 1;
  ret = vector_erase(&vec, index);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 10 &&
           ((int *)vec.data)[1] == 30 &&
           ((int *)vec.data)[2] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_middle\n");
  } else {
    fprintf(stderr, "FAIL: erase_middle\n");
    goto cleanup;
  }

  index = 0;
  ret = vector_erase(&vec, index);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 30 &&
           ((int *)vec.data)[1] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_front\n");
  } else {
    fprintf(stderr, "FAIL: erase_front\n");
    goto cleanup;
  }

  index = 1;
  ret = vector_erase(&vec, index);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_back\n");
  } else {
    fprintf(stderr, "FAIL: erase_back\n");
    goto cleanup;
  }

  index = 1;
  ret = vector_erase(&vec, index);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           ((int *)vec.data)[0] == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: erase_out_of_range\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  vector_destroy(&uninitialized);
  return all_passed;
}

static bool test_vector_clear(void) {
  bool all_passed = true;
  struct vector vec = {0};

  if (vector_init(&vec, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_setup\n");
    return false;
  }

  vector_clear(NULL);
  printf("PASS: clear_null\n");

  vector_clear(&vec);
  bool passed = vector_is_initialized_empty(&vec, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_empty\n");
  } else {
    fprintf(stderr, "FAIL: clear_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30};

  if (vector_prepare(&vec, values, 3, 4) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_setup\n");
    all_passed = false;
    goto cleanup;
  }

  uintptr_t original_address = (uintptr_t)(void *)vec.data;
  vector_clear(&vec);
  passed = vec.data != NULL &&
           vec.size == 0 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(int) &&
           (uintptr_t)(void *)vec.data == original_address;
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: clear_nonempty\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_generic_char(void) {
  bool all_passed = true;

  struct vector vec = {0};
  size_t element_size = sizeof(char);

  int ret = vector_init(&vec, element_size);
  bool passed = ret == 0 && vector_is_initialized_empty(&vec, sizeof(char));
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_init\n");
  } else {
    fprintf(stderr, "FAIL: char_init\n");
    goto cleanup;
  }

  char value = 'A';
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(char) &&
           ((char *)vec.data)[0] == 'A';
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_push_A\n");
  } else {
    fprintf(stderr, "FAIL: char_push_A\n");
    goto cleanup;
  }

  value = 'B';
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(char) &&
           ((char *)vec.data)[0] == 'A' &&
           ((char *)vec.data)[1] == 'B';
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_push_B\n");
  } else {
    fprintf(stderr, "FAIL: char_push_B\n");
    goto cleanup;
  }

  value = 'C';
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(char) &&
           ((char *)vec.data)[0] == 'A' &&
           ((char *)vec.data)[1] == 'B' &&
           ((char *)vec.data)[2] == 'C';
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_push_C\n");
  } else {
    fprintf(stderr, "FAIL: char_push_C\n");
    goto cleanup;
  }

  size_t index = 1;
  char out = 99;
  ret = vector_get(&vec, index, &out);
  passed = ret == 0 &&
           out == 'B' &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(char) &&
           ((char *)vec.data)[0] == 'A' &&
           ((char *)vec.data)[1] == 'B' &&
           ((char *)vec.data)[2] == 'C';
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_get\n");
  } else {
    fprintf(stderr, "FAIL: char_get\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_generic_double(void) {
  bool all_passed = true;

  struct vector vec = {0};
  size_t element_size = sizeof(double);

  int ret = vector_init(&vec, element_size);
  bool passed = ret == 0 && vector_is_initialized_empty(&vec, sizeof(double));
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_init\n");
  } else {
    fprintf(stderr, "FAIL: double_init\n");
    goto cleanup;
  }

  ret = vector_reserve(&vec, 2);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 0 &&
           vec.capacity == 2 &&
           vec.element_size == sizeof(double);
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_reserve\n");
  } else {
    fprintf(stderr, "FAIL: double_reserve\n");
    goto cleanup;
  }

  double value = 1.25;
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 2 &&
           vec.element_size == sizeof(double) &&
           ((double *)vec.data)[0] == 1.25;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_push_1.25\n");
  } else {
    fprintf(stderr, "FAIL: double_push_1.25\n");
    goto cleanup;
  }

  value = 2.5;
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 2 &&
           vec.element_size == sizeof(double) &&
           ((double *)vec.data)[0] == 1.25 &&
           ((double *)vec.data)[1] == 2.5;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_push_2.5\n");
  } else {
    fprintf(stderr, "FAIL: double_push_2.5\n");
    goto cleanup;
  }

  value = 3.75;
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(double) &&
           ((double *)vec.data)[0] == 1.25 &&
           ((double *)vec.data)[1] == 2.5 &&
           ((double *)vec.data)[2] == 3.75;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_push_3.75\n");
  } else {
    fprintf(stderr, "FAIL: double_push_3.75\n");
    goto cleanup;
  }

  size_t index = 1;
  value = 4.5;
  ret = vector_set(&vec, index, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(double) &&
           ((double *)vec.data)[0] == 1.25 &&
           ((double *)vec.data)[1] == 4.5 &&
           ((double *)vec.data)[2] == 3.75;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_set\n");
  } else {
    fprintf(stderr, "FAIL: double_set\n");
    goto cleanup;
  }

  index = 1;
  double out = 99;
  ret = vector_get(&vec, index, &out);
  passed = ret == 0 &&
           out == 4.5 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(double) &&
           ((double *)vec.data)[0] == 1.25 &&
           ((double *)vec.data)[1] == 4.5 &&
           ((double *)vec.data)[2] == 3.75;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_get\n");
  } else {
    fprintf(stderr, "FAIL: double_get\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_generic_struct(void) {
  bool all_passed = true;

  struct sample {
    char tag;
    int id;
    double value;
  };

  struct vector vec = {0};
  size_t element_size = sizeof(struct sample);

  int ret = vector_init(&vec, element_size);
  bool passed =
      ret == 0 && vector_is_initialized_empty(&vec, sizeof(struct sample));
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_init\n");
  } else {
    fprintf(stderr, "FAIL: struct_init\n");
    goto cleanup;
  }

  struct sample value = {
      .tag = 'A',
      .id = 10,
      .value = 1.25,
  };
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(struct sample) &&
           ((struct sample *)vec.data)[0].tag == 'A' &&
           ((struct sample *)vec.data)[0].id == 10 &&
           ((struct sample *)vec.data)[0].value == 1.25;
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_push_0\n");
  } else {
    fprintf(stderr, "FAIL: struct_push_0\n");
    goto cleanup;
  }

  value.tag = 'B';
  value.id = 20;
  value.value = 2.5;
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(struct sample) &&
           ((struct sample *)vec.data)[0].tag == 'A' &&
           ((struct sample *)vec.data)[0].id == 10 &&
           ((struct sample *)vec.data)[0].value == 1.25 &&
           ((struct sample *)vec.data)[1].tag == 'B' &&
           ((struct sample *)vec.data)[1].id == 20 &&
           ((struct sample *)vec.data)[1].value == 2.5;
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_push_1\n");
  } else {
    fprintf(stderr, "FAIL: struct_push_1\n");
    goto cleanup;
  }

  value.tag = 'C';
  value.id = 30;
  value.value = 3.75;
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(struct sample) &&
           ((struct sample *)vec.data)[0].tag == 'A' &&
           ((struct sample *)vec.data)[0].id == 10 &&
           ((struct sample *)vec.data)[0].value == 1.25 &&
           ((struct sample *)vec.data)[1].tag == 'B' &&
           ((struct sample *)vec.data)[1].id == 20 &&
           ((struct sample *)vec.data)[1].value == 2.5 &&
           ((struct sample *)vec.data)[2].tag == 'C' &&
           ((struct sample *)vec.data)[2].id == 30 &&
           ((struct sample *)vec.data)[2].value == 3.75;
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_push_2\n");
  } else {
    fprintf(stderr, "FAIL: struct_push_2\n");
    goto cleanup;
  }

  struct sample value_insert = {
      .tag = 'X',
      .id = 99,
      .value = -9.5,
  };
  size_t index = 1;
  ret = vector_insert(&vec, index, &value_insert);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(struct sample) &&
           ((struct sample *)vec.data)[0].tag == 'A' &&
           ((struct sample *)vec.data)[0].id == 10 &&
           ((struct sample *)vec.data)[0].value == 1.25 &&
           ((struct sample *)vec.data)[1].tag == 'X' &&
           ((struct sample *)vec.data)[1].id == 99 &&
           ((struct sample *)vec.data)[1].value == -9.5 &&
           ((struct sample *)vec.data)[2].tag == 'B' &&
           ((struct sample *)vec.data)[2].id == 20 &&
           ((struct sample *)vec.data)[2].value == 2.5 &&
           ((struct sample *)vec.data)[3].tag == 'C' &&
           ((struct sample *)vec.data)[3].id == 30 &&
           ((struct sample *)vec.data)[3].value == 3.75;
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_insert\n");
  } else {
    fprintf(stderr, "FAIL: struct_insert\n");
    goto cleanup;
  }

  index = 2;
  ret = vector_erase(&vec, index);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(struct sample) &&
           ((struct sample *)vec.data)[0].tag == 'A' &&
           ((struct sample *)vec.data)[0].id == 10 &&
           ((struct sample *)vec.data)[0].value == 1.25 &&
           ((struct sample *)vec.data)[1].tag == 'X' &&
           ((struct sample *)vec.data)[1].id == 99 &&
           ((struct sample *)vec.data)[1].value == -9.5 &&
           ((struct sample *)vec.data)[2].tag == 'C' &&
           ((struct sample *)vec.data)[2].id == 30 &&
           ((struct sample *)vec.data)[2].value == 3.75;
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_erase\n");
  } else {
    fprintf(stderr, "FAIL: struct_erase\n");
    goto cleanup;
  }

  index = 1;
  struct sample out = {0};
  ret = vector_get(&vec, index, &out);
  passed = ret == 0 &&
           out.tag == 'X' &&
           out.id == 99 &&
           out.value == -9.5 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(struct sample) &&
           ((struct sample *)vec.data)[0].tag == 'A' &&
           ((struct sample *)vec.data)[0].id == 10 &&
           ((struct sample *)vec.data)[0].value == 1.25 &&
           ((struct sample *)vec.data)[1].tag == 'X' &&
           ((struct sample *)vec.data)[1].id == 99 &&
           ((struct sample *)vec.data)[1].value == -9.5 &&
           ((struct sample *)vec.data)[2].tag == 'C' &&
           ((struct sample *)vec.data)[2].id == 30 &&
           ((struct sample *)vec.data)[2].value == 3.75;
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_get\n");
  } else {
    fprintf(stderr, "FAIL: struct_get\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_generic_pointer(void) {
  bool all_passed = true;
  struct vector vec = {0};
  size_t element_size = sizeof(const char *);

  int ret = vector_init(&vec, element_size);
  bool passed =
      ret == 0 && vector_is_initialized_empty(&vec, sizeof(const char *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_init\n");
  } else {
    fprintf(stderr, "FAIL: pointer_init\n");
    goto cleanup;
  }

  const char *value = "hello";
  ret = vector_push_back(&vec, &value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(const char *) &&
           ((const char **)vec.data)[0] == value;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_push\n");
  } else {
    fprintf(stderr, "FAIL: pointer_push\n");
    goto cleanup;
  }

  const char *null_value = NULL;
  ret = vector_push_back(&vec, &null_value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(const char *) &&
           ((const char **)vec.data)[0] == value &&
           ((const char **)vec.data)[1] == null_value;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_push_null\n");
  } else {
    fprintf(stderr, "FAIL: pointer_push_null\n");
    goto cleanup;
  }

  const char *out = NULL;
  ret = vector_get(&vec, 0, &out);
  passed = ret == 0 &&
           out == value &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(const char *) &&
           ((const char **)vec.data)[0] == value &&
           ((const char **)vec.data)[1] == null_value;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_get\n");
  } else {
    fprintf(stderr, "FAIL: pointer_get\n");
    goto cleanup;
  }

  out = value;
  ret = vector_pop_back(&vec, &out);
  passed = ret == 0 &&
           out == NULL &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(const char *) &&
           ((const char **)vec.data)[0] == value;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_pop_null\n");
  } else {
    fprintf(stderr, "FAIL: pointer_pop_null\n");
    goto cleanup;
  }

  out = NULL;
  ret = vector_pop_back(&vec, &out);
  passed = ret == 0 &&
           out == value &&
           vec.data != NULL &&
           vec.size == 0 &&
           vec.capacity == 4 &&
           vec.element_size == sizeof(const char *);
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_pop_last\n");
  } else {
    fprintf(stderr, "FAIL: pointer_pop_last\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

int main(void) {
  bool passed = test_vector_init();
  passed &= test_vector_destroy();
  passed &= test_vector_reserve();
  passed &= test_vector_shrink_to_fit();
  passed &= test_vector_queries();
  passed &= test_vector_get();
  passed &= test_vector_set();
  passed &= test_vector_push_back();
  passed &= test_vector_pop_back();
  passed &= test_vector_insert();
  passed &= test_vector_erase();
  passed &= test_vector_clear();
  passed &= test_vector_generic_char();
  passed &= test_vector_generic_double();
  passed &= test_vector_generic_struct();
  passed &= test_vector_generic_pointer();

  if (!passed) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
