#include "deque.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef int (*deque_access_fn)(const struct deque *, void *);
typedef int (*deque_push_fn)(struct deque *, const void *);
typedef int (*deque_pop_fn)(struct deque *, void *);

struct test_case {
  const char *name;
  bool (*run)(void);
};

/* Internal helper */
static bool deque_is_in_empty_state(const struct deque *deque) {
  return deque != NULL && deque_size(deque) == 0 && deque_is_empty(deque);
}

/* Lifecycle */
static bool test_deque_init_success(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_success_return_value\n");
    return false;
  }

  bool passed = deque_is_in_empty_state(&deque);

  if (!passed) {
    fprintf(stderr, "FAIL: init_success_empty_state\n");
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_init_null_deque(void) {
  if (deque_init(NULL, sizeof(int)) != -1) {
    fprintf(stderr, "FAIL: init_null_deque\n");
    return false;
  }

  return true;
}

static bool test_deque_init_zero_element_size(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_zero_element_size_setup\n");
    return false;
  }

  bool passed = false;

  if (deque_init(&deque, 0) != -1) {
    fprintf(stderr, "FAIL: init_zero_element_size_return_value\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: init_zero_element_size_empty_state\n");
    goto cleanup;
  }

  if (deque_push_back(&deque, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: init_zero_element_size_push\n");
    goto cleanup;
  }

  int out = 0;

  if (deque_pop_front(&deque, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: init_zero_element_size_pop\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: init_zero_element_size_final_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

static bool test_deque_init_element_size_overflow(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_element_size_overflow_setup\n");
    return false;
  }

  bool passed = false;

  if (deque_init(&deque, SIZE_MAX) != -1) {
    fprintf(stderr, "FAIL: init_element_size_overflow_return_value\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: init_element_size_overflow_empty_state\n");
    goto cleanup;
  }

  if (deque_push_back(&deque, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: init_element_size_overflow_push\n");
    goto cleanup;
  }

  int out = 0;

  if (deque_pop_front(&deque, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: init_element_size_overflow_pop\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: init_element_size_overflow_final_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

static bool test_deque_destroy_null_deque(void) {
  deque_destroy(NULL);
  return true;
}

static bool test_deque_destroy_zero_initialized(void) {
  struct deque deque = {0};

  deque_destroy(&deque);

  return true;
}

static bool test_deque_destroy_repeated(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_repeated_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: destroy_repeated_push_back\n");
    deque_destroy(&deque);
    return false;
  }

  deque_destroy(&deque);
  deque_destroy(&deque);

  return true;
}

/* Queries */
static bool test_deque_size_null_deque(void) {
  if (deque_size(NULL) != 0) {
    fprintf(stderr, "FAIL: size_null_deque\n");
    return false;
  }

  return true;
}

static bool test_deque_is_empty_null_deque(void) {
  if (!deque_is_empty(NULL)) {
    fprintf(stderr, "FAIL: is_empty_null_deque\n");
    return false;
  }

  return true;
}

/* Element access */
static bool check_access_null_deque(deque_access_fn access, const char *name) {
  int out = -999;

  if (access(NULL, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: %s_null_deque\n", name);
    return false;
  }

  return true;
}

static bool check_access_null_out(deque_access_fn access, const char *name) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: %s_null_out_setup\n", name);
    return false;
  }

  int value = 42;

  if (deque_push_back(&deque, &value) != 0) {
    fprintf(stderr, "FAIL: %s_null_out_push_back\n", name);
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;

  if (access(&deque, NULL) != -1) {
    fprintf(stderr, "FAIL: %s_null_out\n", name);
    passed = false;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: %s_null_out_size\n", name);
    passed = false;
  }

  int out = 0;

  if (access(&deque, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: %s_null_out_value\n", name);
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool check_access_empty(deque_access_fn access, const char *name) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: %s_empty_setup\n", name);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (access(&deque, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: %s_empty\n", name);
    passed = false;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: %s_empty_empty_state\n", name);
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_front_null_deque(void) {
  return check_access_null_deque(deque_front, "front");
}

static bool test_deque_front_null_out(void) {
  return check_access_null_out(deque_front, "front");
}

static bool test_deque_front_empty(void) {
  return check_access_empty(deque_front, "front");
}

static bool test_deque_front_success(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: front_success_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: front_success_push_back_10\n");
    deque_destroy(&deque);
    return false;
  }

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: front_success_push_back_20\n");
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (deque_front(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: front_success_value\n");
    passed = false;
  }

  if (deque_size(&deque) != 2) {
    fprintf(stderr, "FAIL: front_success_size_after_peek\n");
    passed = false;
  }

  out = -999;

  if (deque_front(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: front_success_value_after_peek\n");
    passed = false;
  }

  out = -999;

  if (deque_pop_front(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: front_success_pop\n");
    passed = false;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: front_success_size_after_pop\n");
    passed = false;
  }

  out = -999;

  if (deque_front(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: front_success_value_after_pop\n");
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_back_null_deque(void) {
  return check_access_null_deque(deque_back, "back");
}

static bool test_deque_back_null_out(void) {
  return check_access_null_out(deque_back, "back");
}

static bool test_deque_back_empty(void) {
  return check_access_empty(deque_back, "back");
}

static bool test_deque_back_success(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: back_success_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: back_success_push_back_10\n");
    deque_destroy(&deque);
    return false;
  }

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: back_success_push_back_20\n");
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (deque_back(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: back_success_value\n");
    passed = false;
  }

  if (deque_size(&deque) != 2) {
    fprintf(stderr, "FAIL: back_success_size_after_peek\n");
    passed = false;
  }

  out = -999;

  if (deque_back(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: back_success_value_after_peek\n");
    passed = false;
  }

  out = -999;

  if (deque_pop_back(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: back_success_pop\n");
    passed = false;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: back_success_size_after_pop\n");
    passed = false;
  }

  out = -999;

  if (deque_back(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: back_success_value_after_pop\n");
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

/* Modifiers */
static bool check_push_null_deque(deque_push_fn push, const char *name) {
  int value = 42;
  if (push(NULL, &value) != -1) {
    fprintf(stderr, "FAIL: %s_null_deque\n", name);
    return false;
  }

  return true;
}

static bool check_push_null_value(deque_push_fn push, const char *name) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: %s_null_value_setup\n", name);
    return false;
  }

  if (deque_push_back(&deque, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: %s_null_value_push_back\n", name);
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;

  if (push(&deque, NULL) != -1) {
    fprintf(stderr, "FAIL: %s_null_value\n", name);
    passed = false;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: %s_null_value_size\n", name);
    passed = false;
  }

  int out = -999;

  if (deque_front(&deque, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: %s_null_value_peek\n", name);
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_push_front_null_deque(void) {
  return check_push_null_deque(deque_push_front, "push_front");
}

static bool test_deque_push_front_null_value(void) {
  return check_push_null_value(deque_push_front, "push_front");
}

static bool test_deque_push_front_success(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_front_success_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: push_front_success_push_back\n");
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;

  int value = 42;

  if (deque_push_front(&deque, &value) != 0) {
    fprintf(stderr, "FAIL: push_front_success_return_value\n");
    deque_destroy(&deque);
    return false;
  }

  value = 100;

  if (deque_size(&deque) != 2) {
    fprintf(stderr, "FAIL: push_front_success_size\n");
    passed = false;
  }

  if (deque_is_empty(&deque)) {
    fprintf(stderr, "FAIL: push_front_success_empty_state\n");
    passed = false;
  }

  int out = 0;

  if (deque_front(&deque, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: push_front_success_front\n");
    passed = false;
  }

  out = 0;

  if (deque_back(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: push_front_success_back\n");
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_push_back_null_deque(void) {
  return check_push_null_deque(deque_push_back, "push_back");
}

static bool test_deque_push_back_null_value(void) {
  return check_push_null_value(deque_push_back, "push_back");
}

static bool test_deque_push_back_success(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_back_success_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: push_back_success_push_back\n");
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;

  int value = 42;

  if (deque_push_back(&deque, &value) != 0) {
    fprintf(stderr, "FAIL: push_back_success_return_value\n");
    deque_destroy(&deque);
    return false;
  }

  value = 100;

  if (deque_size(&deque) != 2) {
    fprintf(stderr, "FAIL: push_back_success_size\n");
    passed = false;
  }

  if (deque_is_empty(&deque)) {
    fprintf(stderr, "FAIL: push_back_success_empty_state\n");
    passed = false;
  }

  int out = 0;

  if (deque_front(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: push_back_success_front\n");
    passed = false;
  }

  out = 0;

  if (deque_back(&deque, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: push_back_success_back\n");
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool check_pop_null_deque(deque_pop_fn pop, const char *name) {
  int out = -999;

  if (pop(NULL, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: %s_null_deque\n", name);
    return false;
  }

  return true;
}

static bool check_pop_empty(deque_pop_fn pop, const char *name) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: %s_empty_setup\n", name);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (pop(&deque, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: %s_empty\n", name);
    passed = false;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: %s_empty_empty_state\n", name);
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_pop_front_null_deque(void) {
  return check_pop_null_deque(deque_pop_front, "pop_front");
}

static bool test_deque_pop_front_null_out(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_front_null_out_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: pop_front_null_out_push_back_10\n");
    deque_destroy(&deque);
    return false;
  }

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: pop_front_null_out_push_back_20\n");
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;

  if (deque_pop_front(&deque, NULL) != 0) {
    fprintf(stderr, "FAIL: pop_front_null_out\n");
    passed = false;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: pop_front_null_out_size\n");
    passed = false;
  }

  int out = 0;

  if (deque_front(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: pop_front_null_out_front\n");
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_pop_front_empty(void) {
  return check_pop_empty(deque_pop_front, "pop_front");
}

static bool test_deque_pop_front_success(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_front_success_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: pop_front_success_push_back_10\n");
    deque_destroy(&deque);
    return false;
  }

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: pop_front_success_push_back_20\n");
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (deque_pop_front(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: pop_front_success_first\n");
    passed = false;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: pop_front_success_size\n");
    passed = false;
  }

  out = -999;

  if (deque_pop_front(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: pop_front_success_last\n");
    passed = false;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: pop_front_success_empty_state\n");
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_pop_back_null_deque(void) {
  return check_pop_null_deque(deque_pop_back, "pop_back");
}

static bool test_deque_pop_back_null_out(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_back_null_out_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: pop_back_null_out_push_back_10\n");
    deque_destroy(&deque);
    return false;
  }

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: pop_back_null_out_push_back_20\n");
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;

  if (deque_pop_back(&deque, NULL) != 0) {
    fprintf(stderr, "FAIL: pop_back_null_out\n");
    passed = false;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: pop_back_null_out_size\n");
    passed = false;
  }

  int out = 0;

  if (deque_back(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: pop_back_null_out_back\n");
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_pop_back_empty(void) {
  return check_pop_empty(deque_pop_back, "pop_back");
}

static bool test_deque_pop_back_success(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_back_success_setup\n");
    return false;
  }

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: pop_back_success_push_back_10\n");
    deque_destroy(&deque);
    return false;
  }

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: pop_back_success_push_back_20\n");
    deque_destroy(&deque);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (deque_pop_back(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: pop_back_success_first\n");
    passed = false;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: pop_back_success_size\n");
    passed = false;
  }

  out = -999;

  if (deque_pop_back(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: pop_back_success_last\n");
    passed = false;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: pop_back_success_empty_state\n");
    passed = false;
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_clear_null_deque(void) {
  deque_clear(NULL);
  return true;
}

static bool test_deque_clear_empty(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_empty_setup\n");
    return false;
  }

  deque_clear(&deque);

  bool passed = deque_is_in_empty_state(&deque);

  if (!passed) {
    fprintf(stderr, "FAIL: clear_empty_empty_state\n");
  }

  deque_destroy(&deque);
  return passed;
}

static bool test_deque_clear_nonempty_and_reuse(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_setup\n");
    return false;
  }

  bool passed = false;

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_push_back_10\n");
    goto cleanup;
  }

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_push_back_20\n");
    goto cleanup;
  }

  deque_clear(&deque);

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_empty_state\n");
    goto cleanup;
  }

  if (deque_push_back(&deque, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_push_back_30\n");
    goto cleanup;
  }

  int out = -999;

  if (deque_pop_front(&deque, &out) != 0 || out != 30) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_pop_front\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_final_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

/* Deque behavior */
static bool test_deque_singleton(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: singleton_setup\n");
    return false;
  }

  bool passed = false;

  if (deque_push_front(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: singleton_push_front_10\n");
    goto cleanup;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: singleton_size_after_push_front\n");
    goto cleanup;
  }

  int out = -999;

  if (deque_front(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: singleton_front_10\n");
    goto cleanup;
  }

  out = -999;

  if (deque_back(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: singleton_back_10\n");
    goto cleanup;
  }

  out = -999;

  if (deque_pop_back(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: singleton_pop_back\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: singleton_empty_after_pop_back\n");
    goto cleanup;
  }

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: singleton_push_back_20\n");
    goto cleanup;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: singleton_size_after_push_back\n");
    goto cleanup;
  }

  out = -999;

  if (deque_front(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: singleton_front_20\n");
    goto cleanup;
  }

  out = -999;

  if (deque_back(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: singleton_back_20\n");
    goto cleanup;
  }

  out = -999;

  if (deque_pop_front(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: singleton_pop_front\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: singleton_empty_after_pop_front\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

static bool test_deque_mixed_operation(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: mixed_operation_setup\n");
    return false;
  }

  bool passed = false;

  if (deque_push_back(&deque, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: mixed_operation_push_back_20\n");
    goto cleanup;
  }

  if (deque_push_front(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: mixed_operation_push_front_10\n");
    goto cleanup;
  }

  if (deque_push_back(&deque, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: mixed_operation_push_back_30\n");
    goto cleanup;
  }

  if (deque_push_front(&deque, &(int){5}) != 0) {
    fprintf(stderr, "FAIL: mixed_operation_push_front_5\n");
    goto cleanup;
  }

  int out = -999;

  if (deque_front(&deque, &out) != 0 || out != 5) {
    fprintf(stderr, "FAIL: mixed_operation_front_5\n");
    goto cleanup;
  }

  out = -999;

  if (deque_back(&deque, &out) != 0 || out != 30) {
    fprintf(stderr, "FAIL: mixed_operation_back_30\n");
    goto cleanup;
  }

  out = -999;

  if (deque_pop_front(&deque, &out) != 0 || out != 5) {
    fprintf(stderr, "FAIL: mixed_operation_pop_front_5\n");
    goto cleanup;
  }

  out = -999;

  if (deque_pop_back(&deque, &out) != 0 || out != 30) {
    fprintf(stderr, "FAIL: mixed_operation_pop_back_30\n");
    goto cleanup;
  }

  if (deque_push_back(&deque, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: mixed_operation_push_back_40\n");
    goto cleanup;
  }

  out = -999;

  if (deque_pop_front(&deque, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: mixed_operation_pop_front_10\n");
    goto cleanup;
  }

  out = -999;

  if (deque_pop_back(&deque, &out) != 0 || out != 40) {
    fprintf(stderr, "FAIL: mixed_operation_pop_back_40\n");
    goto cleanup;
  }

  out = -999;

  if (deque_pop_front(&deque, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: mixed_operation_pop_front_20\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: mixed_operation_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

static bool test_deque_alternating_ends(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: alternating_ends_setup\n");
    return false;
  }

  bool passed = false;

  for (int i = 0; i < 100; i++) {
    int out = -999;

    if (i % 2 == 0) {
      if (deque_push_front(&deque, &i) != 0) {
        fprintf(stderr, "FAIL: alternating_ends_push_front (i=%d)\n", i);
        goto cleanup;
      }

      if (deque_pop_back(&deque, &out) != 0 || out != i) {
        fprintf(stderr, "FAIL: alternating_ends_pop_back (i=%d)\n", i);
        goto cleanup;
      }
    } else {
      if (deque_push_back(&deque, &i) != 0) {
        fprintf(stderr, "FAIL: alternating_ends_push_back (i=%d)\n", i);
        goto cleanup;
      }

      if (deque_pop_front(&deque, &out) != 0 || out != i) {
        fprintf(stderr, "FAIL: alternating_ends_pop_front (i=%d)\n", i);
        goto cleanup;
      }
    }

    if (!deque_is_in_empty_state(&deque)) {
      fprintf(stderr, "FAIL: alternating_ends_empty_state (i=%d)\n", i);
      goto cleanup;
    }
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

/* Generic elements */
static bool test_deque_generic_struct(void) {
  struct record {
    int id;
    double value;
  };

  struct deque deque = {0};

  if (deque_init(&deque, sizeof(struct record)) != 0) {
    fprintf(stderr, "FAIL: generic_struct_setup\n");
    return false;
  }

  bool passed = false;

  struct record value = {
      .id = 42,
      .value = 3.25,
  };

  if (deque_push_back(&deque, &value) != 0) {
    fprintf(stderr, "FAIL: generic_struct_push_back\n");
    goto cleanup;
  }

  value.id = 100;
  value.value = 9.5;

  struct record out = {0};

  if (deque_front(&deque, &out) != 0 || out.id != 42 || out.value != 3.25) {
    fprintf(stderr, "FAIL: generic_struct_front\n");
    goto cleanup;
  }

  if (deque_size(&deque) != 1) {
    fprintf(stderr, "FAIL: generic_struct_size\n");
    goto cleanup;
  }

  out = (struct record){0};

  if (deque_pop_front(&deque, &out) != 0 || out.id != 42 || out.value != 3.25) {
    fprintf(stderr, "FAIL: generic_struct_pop_front\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: generic_struct_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

static bool test_deque_generic_pointer(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int *)) != 0) {
    fprintf(stderr, "FAIL: generic_pointer_setup\n");
    return false;
  }

  bool passed = false;

  int a = 10;
  int b = 20;

  int *ptr = &a;

  if (deque_push_back(&deque, &ptr) != 0) {
    fprintf(stderr, "FAIL: generic_pointer_push_back\n");
    goto cleanup;
  }

  ptr = &b;

  int *out = NULL;

  if (deque_front(&deque, &out) != 0 || out != &a || *out != 10) {
    fprintf(stderr, "FAIL: generic_pointer_front\n");
    goto cleanup;
  }

  a = 100;

  out = NULL;

  if (deque_pop_front(&deque, &out) != 0 || out != &a || *out != 100) {
    fprintf(stderr, "FAIL: generic_pointer_pop_front\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: generic_pointer_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

/* Reinitialization */
static bool test_deque_destroy_and_reinitialize(void) {
  struct deque deque = {0};

  if (deque_init(&deque, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_init_int\n");
    return false;
  }

  bool passed = false;

  if (deque_push_back(&deque, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_push_back_int\n");
    goto cleanup;
  }

  deque_destroy(&deque);

  if (deque_init(&deque, sizeof(double)) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_init_double\n");
    return false;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_after_init\n");
    goto cleanup;
  }

  if (deque_push_back(&deque, &(double){3.25}) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_push_back_double\n");
    goto cleanup;
  }

  double out = 0.0;

  if (deque_pop_front(&deque, &out) != 0 || out != 3.25) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_pop_front_double\n");
    goto cleanup;
  }

  if (!deque_is_in_empty_state(&deque)) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  deque_destroy(&deque);
  return passed;
}

int main(void) {
  static const struct test_case tests[] = {
      /* Lifecycle */
      {"init_success", test_deque_init_success},
      {"init_null_deque", test_deque_init_null_deque},
      {"init_zero_element_size", test_deque_init_zero_element_size},
      {"init_element_size_overflow", test_deque_init_element_size_overflow},
      {"destroy_null_deque", test_deque_destroy_null_deque},
      {"destroy_zero_initialized", test_deque_destroy_zero_initialized},
      {"destroy_repeated", test_deque_destroy_repeated},

      /* Queries */
      {"size_null_deque", test_deque_size_null_deque},
      {"is_empty_null_deque", test_deque_is_empty_null_deque},

      /* Element access */
      {"front_null_deque", test_deque_front_null_deque},
      {"front_null_out", test_deque_front_null_out},
      {"front_empty", test_deque_front_empty},
      {"front_success", test_deque_front_success},
      {"back_null_deque", test_deque_back_null_deque},
      {"back_null_out", test_deque_back_null_out},
      {"back_empty", test_deque_back_empty},
      {"back_success", test_deque_back_success},

      /* Modifiers */
      {"push_front_null_deque", test_deque_push_front_null_deque},
      {"push_front_null_value", test_deque_push_front_null_value},
      {"push_front_success", test_deque_push_front_success},
      {"push_back_null_deque", test_deque_push_back_null_deque},
      {"push_back_null_value", test_deque_push_back_null_value},
      {"push_back_success", test_deque_push_back_success},
      {"pop_front_null_deque", test_deque_pop_front_null_deque},
      {"pop_front_null_out", test_deque_pop_front_null_out},
      {"pop_front_empty", test_deque_pop_front_empty},
      {"pop_front_success", test_deque_pop_front_success},
      {"pop_back_null_deque", test_deque_pop_back_null_deque},
      {"pop_back_null_out", test_deque_pop_back_null_out},
      {"pop_back_empty", test_deque_pop_back_empty},
      {"pop_back_success", test_deque_pop_back_success},
      {"clear_null_deque", test_deque_clear_null_deque},
      {"clear_empty", test_deque_clear_empty},
      {"clear_nonempty_and_reuse", test_deque_clear_nonempty_and_reuse},

      /* Deque behavior */
      {"singleton", test_deque_singleton},
      {"mixed_operation", test_deque_mixed_operation},
      {"alternating_ends", test_deque_alternating_ends},

      /* Generic elements */
      {"generic_struct", test_deque_generic_struct},
      {"generic_pointer", test_deque_generic_pointer},

      /* Reinitialization */
      {"destroy_and_reinitialize", test_deque_destroy_and_reinitialize},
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
