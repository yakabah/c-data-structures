#include "ring_buffer.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Test case definition */
struct test_case {
  const char *name;
  bool (*run)(void);
};

/* Internal helpers */
static bool ring_buffer_is_in_initial_state(const struct ring_buffer *buffer,
                                            size_t expected_capacity,
                                            size_t expected_element_size) {
  return buffer != NULL &&
         buffer->data != NULL &&
         buffer->capacity == expected_capacity &&
         buffer->size == 0 &&
         buffer->head == 0 &&
         buffer->element_size == expected_element_size;
}

static bool ring_buffer_is_in_zero_state(const struct ring_buffer *buffer) {
  return buffer != NULL &&
         buffer->data == NULL &&
         buffer->capacity == 0 &&
         buffer->size == 0 &&
         buffer->head == 0 &&
         buffer->element_size == 0;
}

static bool ring_buffer_state_equals(const struct ring_buffer *actual,
                                     const struct ring_buffer *expected) {
  if (actual == NULL || expected == NULL) {
    return false;
  }

  return actual->data == expected->data &&
         actual->capacity == expected->capacity &&
         actual->size == expected->size &&
         actual->head == expected->head &&
         actual->element_size == expected->element_size;
}

static bool check_init_failure(size_t capacity, size_t element_size) {
  struct ring_buffer buffer = {
      .capacity = 10,
      .element_size = sizeof(int),
  };

  const struct ring_buffer before = buffer;

  int ret = ring_buffer_init(&buffer, capacity, element_size);

  if (ret == 0) {
    ring_buffer_destroy(&buffer);
    return false;
  }

  return ret == -1 && ring_buffer_state_equals(&buffer, &before);
}

static bool check_queries(const struct ring_buffer *buffer,
                          size_t expected_size, size_t expected_capacity,
                          bool expected_empty, bool expected_full) {
  return ring_buffer_size(buffer) == expected_size &&
         ring_buffer_capacity(buffer) == expected_capacity &&
         ring_buffer_is_empty(buffer) == expected_empty &&
         ring_buffer_is_full(buffer) == expected_full;
}

static bool ring_buffer_int_at_equals(const struct ring_buffer *buffer,
                                      size_t index, int expected) {
  if (buffer == NULL || buffer->data == NULL) {
    return false;
  }

  if (buffer->element_size != sizeof(int) || index >= buffer->capacity) {
    return false;
  }

  int target;
  const unsigned char *address = buffer->data + index * sizeof(int);

  memcpy(&target, address, sizeof(target));

  return target == expected;
}

/* Lifecycle */
static bool test_ring_buffer_init_success(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 10, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_success_return_value\n");
    return false;
  }

  bool passed = ring_buffer_is_in_initial_state(&buffer, 10, sizeof(int));

  if (!passed) {
    fprintf(stderr, "FAIL: init_success_initial_state\n");
  }

  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_init_null_buffer(void) {
  if (ring_buffer_init(NULL, 10, sizeof(int)) != -1) {
    fprintf(stderr, "FAIL: init_null_buffer\n");
    return false;
  }

  return true;
}

static bool test_ring_buffer_init_zero_capacity(void) {
  return check_init_failure(0, sizeof(int));
}

static bool test_ring_buffer_init_zero_element_size(void) {
  return check_init_failure(10, 0);
}

static bool test_ring_buffer_init_allocation_size_overflow(void) {
  return check_init_failure(SIZE_MAX, 2);
}

static bool test_ring_buffer_destroy_null(void) {
  ring_buffer_destroy(NULL);
  return true;
}

static bool test_ring_buffer_destroy_zero_initialized(void) {
  struct ring_buffer buffer = {0};

  ring_buffer_destroy(&buffer);

  if (!ring_buffer_is_in_zero_state(&buffer)) {
    fprintf(stderr, "FAIL: destroy_zero_initialized\n");
    return false;
  }

  return true;
}

static bool test_ring_buffer_destroy_repeated(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 10, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_repeated_setup\n");
    return false;
  }

  ring_buffer_destroy(&buffer);

  if (!ring_buffer_is_in_zero_state(&buffer)) {
    fprintf(stderr, "FAIL: destroy_repeated_first\n");
    return false;
  }

  ring_buffer_destroy(&buffer);

  if (!ring_buffer_is_in_zero_state(&buffer)) {
    fprintf(stderr, "FAIL: destroy_repeated_second\n");
    return false;
  }

  return true;
}

/* Queries */
static bool test_ring_buffer_queries_null(void) {
  return check_queries(NULL, 0, 0, true, false);
}

static bool test_ring_buffer_queries_zero_initialized(void) {
  struct ring_buffer buffer = {0};

  return check_queries(&buffer, 0, 0, true, false);
}

static bool test_ring_buffer_queries_destroyed(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 10, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: queries_destroyed_setup\n");
    return false;
  }

  ring_buffer_destroy(&buffer);

  return check_queries(&buffer, 0, 0, true, false);
}

static bool test_ring_buffer_queries_empty(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 10, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: queries_empty_setup\n");
    return false;
  }

  bool passed = check_queries(&buffer, 0, 10, true, false);

  ring_buffer_destroy(&buffer);
  return passed;
}

/* Modifiers */
static bool test_ring_buffer_push_null_buffer(void) {
  return ring_buffer_push(NULL, &(int){42}) == -1;
}

static bool test_ring_buffer_push_null_value(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 10, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_null_value_setup\n");
    return false;
  }

  const struct ring_buffer before = buffer;

  bool passed = ring_buffer_push(&buffer, NULL) == -1 &&
                ring_buffer_state_equals(&buffer, &before);

  ring_buffer_destroy(&buffer);

  return passed;
}

static bool test_ring_buffer_push_success(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 10, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_success_setup\n");
    return false;
  }

  int value = 42;
  int ret = ring_buffer_push(&buffer, &value);

  value = 100;

  bool passed = ret == 0 &&
                check_queries(&buffer, 1, 10, false, false) &&
                buffer.head == 0 &&
                ring_buffer_int_at_equals(&buffer, 0, 42);

  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_push_multiple(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_multiple_setup\n");
    return false;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  bool passed = true;

  for (size_t i = 0; i < count; i++) {
    int ret = ring_buffer_push(&buffer, &values[i]);

    passed &= ret == 0 &&
              check_queries(&buffer, i + 1, 4, false, false) &&
              buffer.head == 0 &&
              ring_buffer_int_at_equals(&buffer, i, values[i]);
  }

  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_push_full(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 3, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_full_setup\n");
    return false;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  bool passed = true;

  for (size_t i = 0; i < count; i++) {
    if (ring_buffer_push(&buffer, &values[i]) != 0) {
      passed = false;
      goto cleanup;
    }
  }

  const struct ring_buffer before = buffer;

  int ret = ring_buffer_push(&buffer, &(int){40});

  passed &= ret == -1 &&
            ring_buffer_state_equals(&buffer, &before) &&
            ring_buffer_is_full(&buffer);
  for (size_t i = 0; i < count; i++) {
    passed &= ring_buffer_int_at_equals(&buffer, i, values[i]);
  }

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_push_capacity_one(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 1, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_capacity_one_setup\n");
    return false;
  }

  bool passed = check_queries(&buffer, 0, 1, true, false);

  int ret = ring_buffer_push(&buffer, &(int){10});
  passed &= ret == 0 &&
            check_queries(&buffer, 1, 1, false, true) &&
            ring_buffer_int_at_equals(&buffer, 0, 10);

  if (!passed) {
    goto cleanup;
  }

  ret = ring_buffer_push(&buffer, &(int){20});
  passed &= ret == -1 &&
            check_queries(&buffer, 1, 1, false, true) &&
            ring_buffer_int_at_equals(&buffer, 0, 10);

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

int main(void) {
  static const struct test_case tests[] = {
      /* Lifecycle */
      {"init_success", test_ring_buffer_init_success},
      {"init_null_buffer", test_ring_buffer_init_null_buffer},
      {"init_zero_capacity", test_ring_buffer_init_zero_capacity},
      {"init_zero_element_size", test_ring_buffer_init_zero_element_size},
      {"init_allocation_size_overflow",
       test_ring_buffer_init_allocation_size_overflow},
      {"destroy_null", test_ring_buffer_destroy_null},
      {"destroy_zero_initialized", test_ring_buffer_destroy_zero_initialized},
      {"destroy_repeated", test_ring_buffer_destroy_repeated},

      /* Queries */
      {"queries_null", test_ring_buffer_queries_null},
      {"queries_zero_initialized", test_ring_buffer_queries_zero_initialized},
      {"queries_destroyed", test_ring_buffer_queries_destroyed},
      {"queries_empty", test_ring_buffer_queries_empty},

      /* Modifiers */
      {"push_null_buffer", test_ring_buffer_push_null_buffer},
      {"push_null_value", test_ring_buffer_push_null_value},
      {"push_success", test_ring_buffer_push_success},
      {"push_multiple", test_ring_buffer_push_multiple},
      {"push_full", test_ring_buffer_push_full},
      {"push_capacity_one", test_ring_buffer_push_capacity_one},
  };

  const size_t count = sizeof(tests) / sizeof(tests[0]);
  size_t passed_count = 0;

  for (size_t i = 0; i < count; i++) {
    bool passed = tests[i].run();
    if (passed) {
      passed_count++;
    }

    printf("%s: %s\n", passed ? "PASS" : "FAIL", tests[i].name);
  }

  printf("%zu/%zu tests passed.\n", passed_count, count);

  return passed_count == count ? EXIT_SUCCESS : EXIT_FAILURE;
}
