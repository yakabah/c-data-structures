#include "vector.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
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

static bool test_vector_reserve(void) {
  bool all_passed = true;

  struct vector vec = {0};
  int ret = vector_reserve(&vec, 0);
  bool passed = ret == 0 && vector_is_reset(&vec);
  all_passed &= passed;

  if (passed) {
    printf("PASS: reserve_zero\n");
  } else {
    fprintf(stderr, "FAIL: reserve_zero\n");
    goto cleanup;
  }

  size_t capacity = 4;

  ret = vector_reserve(&vec, capacity);

  passed = ret == 0 && vec.data != NULL && vec.size == 0 && vec.capacity == 4;
  all_passed &= passed;

  if (passed) {
    vec.data[3] = 42;
    printf("PASS: reserve_init\n");
  } else {
    fprintf(stderr, "FAIL: reserve_init\n");
    goto cleanup;
  }

  vec.data[0] = 10;
  vec.data[1] = 20;
  vec.size = 2;
  capacity = 8;

  ret = vector_reserve(&vec, capacity);

  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 8 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20;
  all_passed &= passed;

  if (passed) {
    vec.data[7] = 52;
    printf("PASS: reserve_grow\n");
  } else {
    fprintf(stderr, "FAIL: reserve_grow\n");
    goto cleanup;
  }

  int *original_data = vec.data;
  ret = vector_reserve(&vec, vec.capacity);
  passed = ret == 0 &&
           vec.data == original_data &&
           vec.size == 2 &&
           vec.capacity == 8 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20;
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
           vec.size == 2 &&
           vec.capacity == 8 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20;
  all_passed &= passed;

  if (passed) {
    printf("PASS: reserve_smaller\n");
  } else {
    fprintf(stderr, "FAIL: reserve_smaller\n");
    goto cleanup;
  }

  size_t overflow_capacity = SIZE_MAX / sizeof(*vec.data) + 1;
  ret = vector_reserve(&vec, overflow_capacity);
  passed = ret == -1 &&
           vec.data == original_data &&
           vec.size == 2 &&
           vec.capacity == 8 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20;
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

  struct vector vec = {0};
  ret = vector_shrink_to_fit(&vec);
  passed = ret == 0 && vector_is_reset(&vec);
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

  vec.data[0] = 10;
  vec.data[1] = 20;
  vec.size = 2;

  ret = vector_shrink_to_fit(&vec);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 2 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20;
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
           vec.data[0] == 10 &&
           vec.data[1] == 20;
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_same\n");
  } else {
    fprintf(stderr, "FAIL: shrink_same\n");
    goto cleanup;
  }

  vec.size = 0;
  ret = vector_shrink_to_fit(&vec);
  passed = ret == 0 && vector_is_reset(&vec);
  all_passed &= passed;

  if (passed) {
    printf("PASS: shrink_zero\n");
  } else {
    fprintf(stderr, "FAIL: shrink_zero\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_queries(void) {
  bool all_passed = true;
  struct vector vec = {0};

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

  vec.data[0] = 10;
  vec.data[1] = 20;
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
  ret = vector_get(&vec, index, &out);
  passed = ret == -1 && out == -999;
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

  vec.data[0] = 10;
  vec.data[1] = 20;
  vec.data[2] = 30;
  vec.data[3] = 40;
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

  size_t index = 0;
  int value = 0;
  int ret = vector_set(NULL, index, value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_null_vector\n");
  } else {
    fprintf(stderr, "FAIL: set_null_vector\n");
  }

  index = 0;
  value = 0;
  ret = vector_set(&vec, index, value);
  passed = ret == -1 && vector_is_reset(&vec);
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

  vec.data[0] = 10;
  vec.data[1] = 20;
  vec.data[2] = 30;
  vec.data[3] = 40;
  vec.size = 3;

  index = 1;
  value = 99;
  ret = vector_set(&vec, index, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.data[0] == 10 &&
           vec.data[1] == 99 &&
           vec.data[2] == 30 &&
           vec.data[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_valid\n");
  } else {
    fprintf(stderr, "FAIL: set_valid\n");
    goto cleanup;
  }

  index = 3;
  value = 99;
  ret = vector_set(&vec, index, value);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 3 &&
           vec.capacity == 4 &&
           vec.data[0] == 10 &&
           vec.data[1] == 99 &&
           vec.data[2] == 30 &&
           vec.data[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: set_out_of_range\n");
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_push_back(void) {
  bool all_passed = true;

  struct vector vec = {0};
  int value = 10;
  int ret = vector_push_back(NULL, value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_null\n");
  } else {
    fprintf(stderr, "FAIL: push_null\n");
  }

  ret = vector_push_back(&vec, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.data[0] == 10;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_first\n");
  } else {
    fprintf(stderr, "FAIL: push_first\n");
    goto cleanup;
  }

  value = 20;
  ret = vector_push_back(&vec, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 4 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_with_space\n");
  } else {
    fprintf(stderr, "FAIL: push_with_space\n");
    goto cleanup;
  }

  if (vector_push_back(&vec, 30) != 0 || vector_push_back(&vec, 40) != 0) {
    fprintf(stderr, "FAIL: push_grow_setup\n");
    all_passed = false;
    goto cleanup;
  }

  value = 50;
  ret = vector_push_back(&vec, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 5 &&
           vec.capacity == 8 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20 &&
           vec.data[2] == 30 &&
           vec.data[3] == 40 &&
           vec.data[4] == 50;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_grow\n");
  } else {
    fprintf(stderr, "FAIL: push_grow\n");
    goto cleanup;
  }

  vector_destroy(&vec);
  if (vector_reserve(&vec, 3) != 0 ||
      vector_push_back(&vec, 10) != 0 ||
      vector_push_back(&vec, 20) != 0 ||
      vector_push_back(&vec, 30) != 0) {
    fprintf(stderr, "FAIL: push_grow_non_power_of_two_setup\n");
    all_passed = false;
    goto cleanup;
  }

  value = 40;
  ret = vector_push_back(&vec, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 6 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20 &&
           vec.data[2] == 30 &&
           vec.data[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_grow_non_power_of_two\n");
  } else {
    fprintf(stderr, "FAIL: push_grow_non_power_of_two\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_pop_back(void) {
  bool all_passed = true;

  struct vector vec = {0};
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
  ret = vector_pop_back(&vec, &out);
  passed = ret == -1 && vector_is_reset(&vec) && out == -99;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_empty\n");
  } else {
    fprintf(stderr, "FAIL: pop_empty\n");
    goto cleanup;
  }

  if (vector_reserve(&vec, 2) != 0 ||
      vector_push_back(&vec, 10) != 0 ||
      vector_push_back(&vec, 20) != 0) {
    fprintf(stderr, "FAIL: pop_null_out_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ret = vector_pop_back(&vec, NULL);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 2 &&
           vec.capacity == 2 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20;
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
           vec.data[0] == 10 &&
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
  return all_passed;
}

static int vector_prepare(struct vector *vec, const int *values, size_t count,
                          size_t capacity) {
  if (vec == NULL || (values == NULL && count != 0) || count > capacity) {
    return -1;
  }

  vector_destroy(vec);

  if (vector_reserve(vec, capacity) != 0) {
    return -1;
  }

  for (size_t i = 0; i < count; i++) {
    if (vector_push_back(vec, values[i]) != 0) {
      return -1;
    }
  }

  return 0;
}

static bool test_vector_insert(void) {
  bool all_passed = true;
  struct vector vec = {0};

  size_t index = 0;
  int value = 10;
  int ret = vector_insert(NULL, index, value);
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
  ret = vector_insert(&vec, index, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 1 &&
           vec.capacity == 4 &&
           vec.data[0] == 10;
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
  ret = vector_insert(&vec, index, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.data[0] == 99 &&
           vec.data[1] == 10 &&
           vec.data[2] == 20 &&
           vec.data[3] == 30;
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
  ret = vector_insert(&vec, index, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.data[0] == 10 &&
           vec.data[1] == 99 &&
           vec.data[2] == 20 &&
           vec.data[3] == 30;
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
  ret = vector_insert(&vec, index, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20 &&
           vec.data[2] == 30 &&
           vec.data[3] == 99;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_back\n");
  } else {
    fprintf(stderr, "FAIL: insert_back\n");
    goto cleanup;
  }

  const int grow_values[] = {10, 20, 30, 40};

  if (vector_prepare(&vec, grow_values, 4, 4) != 0) {
    fprintf(stderr, "FAIL: insert_grow_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 1;
  value = 99;
  ret = vector_insert(&vec, index, value);
  passed = ret == 0 &&
           vec.data != NULL &&
           vec.size == 5 &&
           vec.capacity == 8 &&
           vec.data[0] == 10 &&
           vec.data[1] == 99 &&
           vec.data[2] == 20 &&
           vec.data[3] == 30 &&
           vec.data[4] == 40;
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
  ret = vector_insert(&vec, index, value);
  passed = ret == -1 &&
           vec.data != NULL &&
           vec.size == 4 &&
           vec.capacity == 4 &&
           vec.data[0] == 10 &&
           vec.data[1] == 20 &&
           vec.data[2] == 30 &&
           vec.data[3] == 40;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: insert_out_of_range\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_erase(void) {
  bool all_passed = true;
  struct vector vec = {0};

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
  ret = vector_erase(&vec, index);
  passed = ret == -1 && vector_is_reset(&vec);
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
           vec.data[0] == 10 &&
           vec.data[1] == 30 &&
           vec.data[2] == 40;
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
           vec.data[0] == 30 &&
           vec.data[1] == 40;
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
           vec.data[0] == 30;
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
           vec.data[0] == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: erase_out_of_range\n");
    goto cleanup;
  }

cleanup:
  vector_destroy(&vec);
  return all_passed;
}

static bool test_vector_clear(void) {
  bool all_passed = true;
  struct vector vec = {0};

  vector_clear(NULL);
  printf("PASS: clear_null\n");

  vector_clear(&vec);
  bool passed = vector_is_reset(&vec);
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

  if (!passed) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
