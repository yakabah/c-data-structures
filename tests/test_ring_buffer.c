#include "ring_buffer.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function pointer types */
typedef int (*ring_buffer_access_fn)(const struct ring_buffer *, void *);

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

static bool test_ring_buffer_pop_null_buffer(void) {
  int out = 999;
  return ring_buffer_pop(NULL, &out) == -1 && out == 999;
}

static bool test_ring_buffer_pop_empty(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_empty_setup\n");
    return false;
  }

  const struct ring_buffer before = buffer;
  int out = 999;

  int ret = ring_buffer_pop(&buffer, &out);

  bool passed =
      ret == -1 && out == 999 && ring_buffer_state_equals(&buffer, &before);

  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_pop_success(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_success_setup\n");
    return false;
  }

  bool passed = true;

  if (ring_buffer_push(&buffer, &(int){10}) != 0 ||
      ring_buffer_push(&buffer, &(int){20}) != 0) {
    passed = false;
    goto cleanup;
  }

  int out = 999;

  int ret = ring_buffer_pop(&buffer, &out);
  passed &= ret == 0 &&
            out == 10 &&
            buffer.head == 1 &&
            check_queries(&buffer, 1, 4, false, false) &&
            ring_buffer_int_at_equals(&buffer, 1, 20);

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_pop_null_out(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_null_out_setup\n");
    return false;
  }

  bool passed = true;

  if (ring_buffer_push(&buffer, &(int){10}) != 0) {
    passed = false;
    goto cleanup;
  }

  int ret = ring_buffer_pop(&buffer, NULL);
  passed &=
      ret == 0 && check_queries(&buffer, 0, 4, true, false) && buffer.head == 1;

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_pop_capacity_one(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 1, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_capacity_one_setup\n");
    return false;
  }

  bool passed = true;

  if (ring_buffer_push(&buffer, &(int){10}) != 0) {
    passed = false;
    goto cleanup;
  }

  int out = 999;

  int ret = ring_buffer_pop(&buffer, &out);
  passed &= ret == 0 &&
            out == 10 &&
            check_queries(&buffer, 0, 1, true, false) &&
            buffer.head == 0;

  if (ring_buffer_push(&buffer, &(int){20}) != 0) {
    passed = false;
    goto cleanup;
  }

  out = 999;

  ret = ring_buffer_pop(&buffer, &out);
  passed &= ret == 0 &&
            out == 20 &&
            check_queries(&buffer, 0, 1, true, false) &&
            buffer.head == 0;

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_clear_null(void) {
  ring_buffer_clear(NULL);
  return true;
}

static bool test_ring_buffer_clear_uninitialized_states(void) {
  struct ring_buffer buffer = {0};
  ring_buffer_clear(&buffer);
  bool passed = ring_buffer_is_in_zero_state(&buffer);

  ring_buffer_destroy(&buffer);
  ring_buffer_clear(&buffer);
  passed &= ring_buffer_is_in_zero_state(&buffer);

  return passed;
}

static bool test_ring_buffer_clear_empty(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    return false;
  }

  const struct ring_buffer before = buffer;
  ring_buffer_clear(&buffer);

  bool passed = ring_buffer_state_equals(&buffer, &before);

  ring_buffer_destroy(&buffer);

  return passed;
}

static bool test_ring_buffer_clear_nonempty_and_reuse(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    return false;
  }

  bool passed = ring_buffer_is_empty(&buffer);

  if (ring_buffer_push(&buffer, &(int){10}) != 0 ||
      !check_queries(&buffer, 1, 4, false, false)) {
    passed = false;
    goto cleanup;
  }

  if (ring_buffer_push(&buffer, &(int){20}) != 0 ||
      !check_queries(&buffer, 2, 4, false, false)) {
    passed = false;
    goto cleanup;
  }

  const unsigned char *data_before = buffer.data;

  ring_buffer_clear(&buffer);
  passed &= buffer.data == data_before &&
            ring_buffer_is_in_initial_state(&buffer, 4, sizeof(int));

  if (ring_buffer_push(&buffer, &(int){30}) != 0 ||
      !check_queries(&buffer, 1, 4, false, false)) {
    passed = false;
    goto cleanup;
  }

  int out = 999;

  passed &= ring_buffer_pop(&buffer, &out) == 0 &&
            out == 30 &&
            buffer.head == 1 &&
            ring_buffer_is_empty(&buffer);

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_clear_wrap_around(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 3, sizeof(int)) != 0) {
    return false;
  }

  bool passed = ring_buffer_is_empty(&buffer);

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (ring_buffer_push(&buffer, &values[i]) != 0 ||
        !check_queries(&buffer, i + 1, 3, false, i == 2)) {
      passed = false;
      goto cleanup;
    }
  }

  int out = 999;
  passed &= ring_buffer_pop(&buffer, &out) == 0 &&
            out == 10 &&
            buffer.head == 1 &&
            check_queries(&buffer, 2, 3, false, false);

  if (!passed) {
    goto cleanup;
  }

  if (ring_buffer_push(&buffer, &(int){40}) != 0 ||
      !check_queries(&buffer, 3, 3, false, true)) {
    passed = false;
    goto cleanup;
  }

  const unsigned char *data_before = buffer.data;

  ring_buffer_clear(&buffer);

  passed &= buffer.data == data_before &&
            ring_buffer_is_in_initial_state(&buffer, 3, sizeof(int));

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

/* Element access */
static bool check_access_null_buffer(ring_buffer_access_fn access) {
  int out = 999;

  return access(NULL, &out) == -1 && out == 999;
}

static bool check_access_null_out(ring_buffer_access_fn access) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    return false;
  }

  if (ring_buffer_push(&buffer, &(int){10}) != 0) {
    ring_buffer_destroy(&buffer);
    return false;
  }

  const struct ring_buffer before = buffer;
  int ret = access(&buffer, NULL);
  bool passed = ret == -1 && ring_buffer_state_equals(&buffer, &before);

  ring_buffer_destroy(&buffer);

  return passed;
}

static bool check_access_empty(ring_buffer_access_fn access) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    return false;
  }

  const struct ring_buffer before = buffer;

  int out = 999;
  int ret = access(&buffer, &out);
  bool passed =
      ret == -1 && out == 999 && ring_buffer_state_equals(&buffer, &before);

  ring_buffer_destroy(&buffer);

  return passed;
}

static bool check_access_success(ring_buffer_access_fn access, int expected) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    return false;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (ring_buffer_push(&buffer, &values[i]) != 0) {
      ring_buffer_destroy(&buffer);
      return false;
    }
  }

  const struct ring_buffer before = buffer;

  int out = 999;
  int ret = access(&buffer, &out);
  bool passed =
      ret == 0 && out == expected && ring_buffer_state_equals(&buffer, &before);

  for (size_t i = 0; i < count; i++) {
    passed &= ring_buffer_int_at_equals(&buffer, i, values[i]);
  }

  ring_buffer_destroy(&buffer);

  return passed;
}

static bool test_ring_buffer_front_null_buffer(void) {
  return check_access_null_buffer(ring_buffer_front);
}

static bool test_ring_buffer_front_null_out(void) {
  return check_access_null_out(ring_buffer_front);
}

static bool test_ring_buffer_front_empty(void) {
  return check_access_empty(ring_buffer_front);
}

static bool test_ring_buffer_front_success(void) {
  return check_access_success(ring_buffer_front, 10);
}

static bool test_ring_buffer_back_null_buffer(void) {
  return check_access_null_buffer(ring_buffer_back);
}

static bool test_ring_buffer_back_null_out(void) {
  return check_access_null_out(ring_buffer_back);
}

static bool test_ring_buffer_back_empty(void) {
  return check_access_empty(ring_buffer_back);
}

static bool test_ring_buffer_back_success(void) {
  return check_access_success(ring_buffer_back, 30);
}

static bool test_ring_buffer_access_singleton(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    return false;
  }

  if (ring_buffer_push(&buffer, &(int){42}) != 0) {
    ring_buffer_destroy(&buffer);
    return false;
  }

  const struct ring_buffer before = buffer;
  int out = 999;
  int ret = ring_buffer_front(&buffer, &out);
  bool passed = ret == 0 &&
                out == 42 &&
                ring_buffer_state_equals(&buffer, &before) &&
                ring_buffer_int_at_equals(&buffer, 0, 42);

  out = 999;
  ret = ring_buffer_back(&buffer, &out);
  passed &= ret == 0 &&
            out == 42 &&
            ring_buffer_state_equals(&buffer, &before) &&
            ring_buffer_int_at_equals(&buffer, 0, 42);

  ring_buffer_destroy(&buffer);

  return passed;
}

static bool test_ring_buffer_access_wrap_around(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    return false;
  }

  const int initial_values[] = {10, 20, 30};
  const size_t initial_count =
      sizeof(initial_values) / sizeof(initial_values[0]);

  const int additional_values[] = {40, 50};
  const size_t additional_count =
      sizeof(additional_values) / sizeof(additional_values[0]);

  bool passed = true;

  for (size_t i = 0; i < initial_count; i++) {
    passed &= ring_buffer_push(&buffer, &initial_values[i]) == 0 &&
              check_queries(&buffer, i + 1, 4, false, false);

    if (!passed) {
      goto cleanup;
    }
  }

  int out = 999;

  int ret = ring_buffer_pop(&buffer, &out);
  passed &= ret == 0 &&
            out == 10 &&
            check_queries(&buffer, 2, 4, false, false) &&
            buffer.head == 1;

  if (!passed) {
    goto cleanup;
  }

  out = 999;

  ret = ring_buffer_pop(&buffer, &out);
  passed &= ret == 0 &&
            out == 20 &&
            check_queries(&buffer, 1, 4, false, false) &&
            buffer.head == 2;

  if (!passed) {
    goto cleanup;
  }

  for (size_t i = 0; i < additional_count; i++) {
    passed &= ring_buffer_push(&buffer, &additional_values[i]) == 0 &&
              check_queries(&buffer, i + 2, 4, false, false);

    if (!passed) {
      goto cleanup;
    }
  }

  const struct ring_buffer before = buffer;

  out = 999;

  passed &= check_queries(&buffer, 3, 4, false, false) &&
            buffer.head == 2 &&
            ring_buffer_front(&buffer, &out) == 0 &&
            out == 30 &&
            ring_buffer_back(&buffer, &out) == 0 &&
            out == 50 &&
            ring_buffer_state_equals(&buffer, &before);

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

/* Ring buffer behavior */
static bool test_ring_buffer_wrap_around(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 3, sizeof(int)) != 0) {
    return false;
  }

  const int initial_values[] = {10, 20, 30};
  const size_t initial_count =
      sizeof(initial_values) / sizeof(initial_values[0]);

  const int additional_values[] = {40, 50};
  const size_t additional_count =
      sizeof(additional_values) / sizeof(additional_values[0]);

  const int expected_values[] = {30, 40, 50};
  const size_t expected_count =
      sizeof(expected_values) / sizeof(expected_values[0]);

  bool passed = true;

  for (size_t i = 0; i < initial_count; i++) {
    passed &= ring_buffer_push(&buffer, &initial_values[i]) == 0 &&
              check_queries(&buffer, i + 1, 3, false, i == 2);

    if (!passed) {
      goto cleanup;
    }
  }

  int out = 999;

  int ret = ring_buffer_pop(&buffer, &out);
  passed &= ret == 0 &&
            out == 10 &&
            check_queries(&buffer, 2, 3, false, false) &&
            buffer.head == 1;

  if (!passed) {
    goto cleanup;
  }

  out = 999;

  ret = ring_buffer_pop(&buffer, &out);
  passed &= ret == 0 &&
            out == 20 &&
            check_queries(&buffer, 1, 3, false, false) &&
            buffer.head == 2;

  if (!passed) {
    goto cleanup;
  }

  for (size_t i = 0; i < additional_count; i++) {
    passed &= ring_buffer_push(&buffer, &additional_values[i]) == 0 &&
              check_queries(&buffer, i + 2, 3, false, i == 1);

    if (!passed) {
      goto cleanup;
    }
  }

  passed &= check_queries(&buffer, 3, 3, false, true) &&
            ring_buffer_int_at_equals(&buffer, 0, 40) &&
            ring_buffer_int_at_equals(&buffer, 1, 50) &&
            ring_buffer_int_at_equals(&buffer, 2, 30);

  if (!passed) {
    goto cleanup;
  }

  for (size_t i = 0; i < expected_count; i++) {
    out = 999;

    passed &= ring_buffer_pop(&buffer, &out) == 0 &&
              out == expected_values[i] &&
              check_queries(&buffer, 2 - i, 3, i == 2, false) &&
              buffer.head == i;

    if (!passed) {
      goto cleanup;
    }
  }

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_multiple_wrap_arounds(void) {
  const size_t capacity = 7;
  const size_t total = 1000;

  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, capacity, sizeof(size_t)) != 0) {
    return false;
  }

  bool success = false;

  for (size_t i = 0; i < capacity; i++) {
    if (ring_buffer_push(&buffer, &i) != 0) {
      goto cleanup;
    }
  }

  if (!check_queries(&buffer, capacity, capacity, false, true)) {
    goto cleanup;
  }

  for (size_t i = capacity; i < total; i++) {
    size_t out = 9999;

    if (ring_buffer_pop(&buffer, &out) != 0 ||
        out != i - capacity ||
        !check_queries(&buffer, capacity - 1, capacity, false, false) ||
        ring_buffer_push(&buffer, &i) != 0 ||
        !check_queries(&buffer, capacity, capacity, false, true) ||
        ring_buffer_front(&buffer, &out) != 0 ||
        out != i - capacity + 1 ||
        ring_buffer_back(&buffer, &out) != 0 ||
        out != i) {
      fprintf(stderr, "FAIL: multiple_wrap_arounds i=%zu\n", i);
      goto cleanup;
    }
  }

  for (size_t i = total - capacity; i < total; i++) {
    size_t out = 9999;

    if (ring_buffer_pop(&buffer, &out) != 0 || out != i) {
      goto cleanup;
    }
  }

  if (!check_queries(&buffer, 0, capacity, true, false)) {
    goto cleanup;
  }

  success = true;

cleanup:
  ring_buffer_destroy(&buffer);
  return success;
}

/* Generic elements */
struct test_record {
  char type;
  int id;
  double value;
};

static bool test_record_equals(const struct test_record *actual,
                               const struct test_record *expected) {
  if (actual == NULL || expected == NULL) {
    return false;
  }

  return actual->type == expected->type &&
         actual->id == expected->id &&
         actual->value == expected->value;
}

static bool test_ring_buffer_generic_struct(void) {
  struct test_record values[] = {
      {'A', 10, 1.25},
      {'B', 20, 2.50},
      {'C', 30, 3.75},
  };

  const struct test_record expected[] = {
      {'A', 10, 1.25},
      {'B', 20, 2.50},
      {'C', 30, 3.75},
  };

  const size_t count = sizeof(values) / sizeof(values[0]);

  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, count, sizeof(struct test_record)) != 0) {
    return false;
  }

  bool passed = check_queries(&buffer, 0, count, true, false);

  for (size_t i = 0; i < count; i++) {
    if (ring_buffer_push(&buffer, &values[i]) != 0 ||
        !check_queries(&buffer, i + 1, count, false, i == count - 1)) {
      passed = false;
      goto cleanup;
    }
  }

  values[0].id = 999;
  values[0].value = 100.0;

  struct test_record out = {0};

  passed &= ring_buffer_front(&buffer, &out) == 0 &&
            test_record_equals(&out, &expected[0]) &&
            ring_buffer_back(&buffer, &out) == 0 &&
            test_record_equals(&out, &expected[count - 1]);

  if (!passed) {
    goto cleanup;
  }

  for (size_t i = 0; i < count; i++) {
    out = (struct test_record){0};

    if (ring_buffer_pop(&buffer, &out) != 0 ||
        !test_record_equals(&out, &expected[i]) ||
        !check_queries(&buffer, count - i - 1, count, i == count - 1, false)) {
      passed = false;
      goto cleanup;
    }
  }

  passed &= ring_buffer_is_empty(&buffer);

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

static bool test_ring_buffer_generic_pointer(void) {
  int a = 10;
  int b = 20;

  int *p = &a;
  int *q = &b;
  int *null_ptr = NULL;

  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 3, sizeof(int *)) != 0) {
    return false;
  }

  bool passed = true;

  if (ring_buffer_push(&buffer, &p) != 0 ||
      ring_buffer_push(&buffer, &q) != 0 ||
      ring_buffer_push(&buffer, &null_ptr) != 0) {
    passed = false;
    goto cleanup;
  }

  p = &b;
  a = 100;

  int *out = NULL;

  passed &= ring_buffer_front(&buffer, &out) == 0 &&
            out == &a &&
            *out == 100 &&
            ring_buffer_back(&buffer, &out) == 0 &&
            out == NULL;

  if (!passed) {
    goto cleanup;
  }

  out = NULL;

  passed &= ring_buffer_pop(&buffer, &out) == 0 &&
            out == &a &&
            *out == 100 &&
            ring_buffer_pop(&buffer, &out) == 0 &&
            out == &b &&
            *out == 20 &&
            ring_buffer_pop(&buffer, &out) == 0 &&
            out == NULL;

  passed &= ring_buffer_is_empty(&buffer);

cleanup:
  ring_buffer_destroy(&buffer);
  return passed;
}

/* Reinitialization */
static bool test_ring_buffer_destroy_and_reinitialize(void) {
  struct ring_buffer buffer = {0};

  if (ring_buffer_init(&buffer, 4, sizeof(int)) != 0) {
    return false;
  }

  bool passed = true;

  if (ring_buffer_push(&buffer, &(int){10}) != 0 ||
      ring_buffer_push(&buffer, &(int){20}) != 0 ||
      !check_queries(&buffer, 2, 4, false, false)) {
    passed = false;
    goto cleanup;
  }

  ring_buffer_destroy(&buffer);

  passed &= check_queries(&buffer, 0, 0, true, false);

  if (!passed) {
    goto cleanup;
  }

  if (ring_buffer_init(&buffer, 2, sizeof(double)) != 0) {
    return false;
  }

  if (ring_buffer_push(&buffer, &(double){1.25}) != 0 ||
      ring_buffer_push(&buffer, &(double){2.50}) != 0 ||
      !check_queries(&buffer, 2, 2, false, true)) {
    passed = false;
    goto cleanup;
  }

  double out = 9.99;

  if (ring_buffer_pop(&buffer, &out) != 0 ||
      out != 1.25 ||
      !check_queries(&buffer, 1, 2, false, false) ||
      ring_buffer_pop(&buffer, &out) != 0 ||
      out != 2.50 ||
      !check_queries(&buffer, 0, 2, true, false)) {
    passed = false;
    goto cleanup;
  }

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
      {"pop_null_buffer", test_ring_buffer_pop_null_buffer},
      {"pop_empty", test_ring_buffer_pop_empty},
      {"pop_success", test_ring_buffer_pop_success},
      {"pop_null_out", test_ring_buffer_pop_null_out},
      {"pop_capacity_one", test_ring_buffer_pop_capacity_one},
      {"clear_null", test_ring_buffer_clear_null},
      {"clear_uninitialized_states",
       test_ring_buffer_clear_uninitialized_states},
      {"clear_empty", test_ring_buffer_clear_empty},
      {"clear_nonempty_and_reuse", test_ring_buffer_clear_nonempty_and_reuse},
      {"clear_wrap_around", test_ring_buffer_clear_wrap_around},

      /* Element access */
      {"front_null_buffer", test_ring_buffer_front_null_buffer},
      {"front_null_out", test_ring_buffer_front_null_out},
      {"front_empty", test_ring_buffer_front_empty},
      {"front_success", test_ring_buffer_front_success},
      {"back_null_buffer", test_ring_buffer_back_null_buffer},
      {"back_null_out", test_ring_buffer_back_null_out},
      {"back_empty", test_ring_buffer_back_empty},
      {"back_success", test_ring_buffer_back_success},
      {"access_singleton", test_ring_buffer_access_singleton},
      {"access_wrap_around", test_ring_buffer_access_wrap_around},

      /* Ring buffer behavior */
      {"wrap_around", test_ring_buffer_wrap_around},
      {"multiple_wrap_arounds", test_ring_buffer_multiple_wrap_arounds},

      /* Generic elements */
      {"generic_struct", test_ring_buffer_generic_struct},
      {"generic_pointer", test_ring_buffer_generic_pointer},

      /* Reinitialization */
      {"destroy_and_reinitialize", test_ring_buffer_destroy_and_reinitialize},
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
