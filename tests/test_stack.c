#include "stack.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct test_case {
  const char *name;
  bool (*run)(void);
};

/* Internal helpers */
static bool stack_is_in_empty_state(const struct stack *stack) {
  return stack != NULL && stack_size(stack) == 0 && stack_is_empty(stack);
}

/* Lifecycle */
static bool test_stack_init_success(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_success_return_value\n");
    return false;
  }

  bool passed = stack_is_in_empty_state(&stack);

  if (!passed) {
    fprintf(stderr, "FAIL: init_success_empty_state\n");
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_init_null_stack(void) {
  if (stack_init(NULL, sizeof(int)) != -1) {
    fprintf(stderr, "FAIL: init_null_stack\n");
    return false;
  }

  return true;
}

static bool test_stack_init_zero_element_size(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_zero_element_size_setup\n");
    return false;
  }

  bool passed = false;

  if (stack_init(&stack, 0) != -1) {
    fprintf(stderr, "FAIL: init_zero_element_size_return_value\n");
    goto cleanup;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: init_zero_element_size_empty_state\n");
    goto cleanup;
  }

  if (stack_push(&stack, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: init_zero_element_size_push\n");
    goto cleanup;
  }

  int out = 0;

  if (stack_pop(&stack, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: init_zero_element_size_pop\n");
    goto cleanup;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: init_zero_element_size_final_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  stack_destroy(&stack);
  return passed;
}

static bool test_stack_destroy_null_stack(void) {
  stack_destroy(NULL);
  return true;
}

static bool test_stack_destroy_zero_initialized(void) {
  struct stack stack = {0};

  stack_destroy(&stack);

  bool passed = stack_is_in_empty_state(&stack);

  if (!passed) {
    fprintf(stderr, "FAIL: destroy_zero_initialized_empty_state\n");
  }

  return passed;
}

static bool test_stack_destroy_repeated(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_repeated_setup\n");
    return false;
  }

  stack_destroy(&stack);

  bool passed = true;

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: destroy_repeated_first\n");
    passed = false;
  }

  stack_destroy(&stack);

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: destroy_repeated_second\n");
    passed = false;
  }

  return passed;
}

/* Queries */
static bool test_stack_size_null_stack(void) {
  if (stack_size(NULL) != 0) {
    fprintf(stderr, "FAIL: size_null_stack\n");
    return false;
  }

  return true;
}

static bool test_stack_is_empty_null_stack(void) {
  if (!stack_is_empty(NULL)) {
    fprintf(stderr, "FAIL: is_empty_null_stack\n");
    return false;
  }

  return true;
}

static bool test_stack_queries_zero_initialized(void) {
  struct stack stack = {0};

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: queries_zero_initialized\n");
    return false;
  }

  return true;
}

/* Element access */
static bool test_stack_peek_null_stack(void) {
  int out = -999;
  if (stack_peek(NULL, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: peek_null_stack\n");
    return false;
  }

  return true;
}

static bool test_stack_peek_null_out(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: peek_null_out_setup\n");
    return false;
  }

  if (stack_push(&stack, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: peek_null_out_push\n");
    stack_destroy(&stack);
    return false;
  }

  bool passed = true;

  if (stack_peek(&stack, NULL) != -1) {
    fprintf(stderr, "FAIL: peek_null_out\n");
    passed = false;
  }

  if (stack_size(&stack) != 1) {
    fprintf(stderr, "FAIL: peek_null_out_size\n");
    passed = false;
  }

  int out = 0;

  if (stack_peek(&stack, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: peek_null_out_peek\n");
    passed = false;
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_peek_empty(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: peek_empty_setup\n");
    return false;
  }

  bool passed = true;
  int out = -999;

  if (stack_peek(&stack, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: peek_empty\n");
    passed = false;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: peek_empty_empty_state\n");
    passed = false;
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_peek_success(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: peek_success_setup\n");
    return false;
  }

  if (stack_push(&stack, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: peek_success_push\n");
    stack_destroy(&stack);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (stack_peek(&stack, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: peek_success\n");
    passed = false;
  }

  if (stack_size(&stack) != 1) {
    fprintf(stderr, "FAIL: peek_success_size\n");
    passed = false;
  }

  out = -999;

  if (stack_peek(&stack, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: peek_success_peek\n");
    passed = false;
  }

  stack_destroy(&stack);
  return passed;
}

/* Modifiers */
static bool test_stack_push_null_stack(void) {
  int value = 42;
  if (stack_push(NULL, &value) != -1) {
    fprintf(stderr, "FAIL: push_null_stack\n");
    return false;
  }

  return true;
}

static bool test_stack_push_null_value(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_null_value_setup\n");
    return false;
  }

  bool passed = true;

  if (stack_push(&stack, NULL) != -1) {
    fprintf(stderr, "FAIL: push_null_value\n");
    passed = false;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: push_null_value_empty_state\n");
    passed = false;
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_push_success(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_success_setup\n");
    return false;
  }

  bool passed = true;

  int value = 42;

  if (stack_push(&stack, &value) != 0) {
    fprintf(stderr, "FAIL: push_success_return_value\n");
    stack_destroy(&stack);
    return false;
  }

  value = 100;

  if (stack_size(&stack) != 1) {
    fprintf(stderr, "FAIL: push_success_size\n");
    passed = false;
  }

  if (stack_is_empty(&stack)) {
    fprintf(stderr, "FAIL: push_success_empty_state\n");
    passed = false;
  }

  int out = 0;

  if (stack_peek(&stack, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: push_success_peek\n");
    passed = false;
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_pop_null_stack(void) {
  int out = -999;

  if (stack_pop(NULL, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: pop_null_stack\n");
    return false;
  }

  return true;
}

static bool test_stack_pop_null_out(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_null_out_setup\n");
    return false;
  }

  if (stack_push(&stack, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: pop_null_out_push\n");
    stack_destroy(&stack);
    return false;
  }

  bool passed = true;

  if (stack_pop(&stack, NULL) != -1) {
    fprintf(stderr, "FAIL: pop_null_out\n");
    passed = false;
  }

  if (stack_size(&stack) != 1) {
    fprintf(stderr, "FAIL: pop_null_out_size\n");
    passed = false;
  }

  int out = 0;

  if (stack_peek(&stack, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: pop_null_out_peek\n");
    passed = false;
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_pop_empty(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_empty_setup\n");
    return false;
  }

  bool passed = true;
  int out = -999;

  if (stack_pop(&stack, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: pop_empty\n");
    passed = false;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: pop_empty_empty_state\n");
    passed = false;
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_pop_success(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_success_setup\n");
    return false;
  }

  if (stack_push(&stack, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: pop_success_push\n");
    stack_destroy(&stack);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (stack_pop(&stack, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: pop_success\n");
    passed = false;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: pop_success_empty_state\n");
    passed = false;
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_clear_null_stack(void) {
  stack_clear(NULL);
  return true;
}

static bool test_stack_clear_uninitialized_states(void) {
  struct stack stack = {0};
  stack_clear(&stack);

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: clear_uninitialized_states_zero\n");
    return false;
  }

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_uninitialized_states_setup\n");
    return false;
  }

  stack_destroy(&stack);
  stack_clear(&stack);

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: clear_uninitialized_states_destroyed\n");
    return false;
  }

  return true;
}

static bool test_stack_clear_empty(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_empty_setup\n");
    return false;
  }

  stack_clear(&stack);

  bool passed = stack_is_in_empty_state(&stack);

  if (!passed) {
    fprintf(stderr, "FAIL: clear_empty_empty_state\n");
  }

  stack_destroy(&stack);
  return passed;
}

static bool test_stack_clear_nonempty_and_reuse(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_setup\n");
    return false;
  }

  bool passed = false;

  if (stack_push(&stack, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_push_10\n");
    goto cleanup;
  }

  if (stack_push(&stack, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_push_20\n");
    goto cleanup;
  }

  if (stack_push(&stack, &(int){30}) != 0 || stack_size(&stack) != 3) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_push_30\n");
    goto cleanup;
  }

  stack_clear(&stack);

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_empty_state\n");
    goto cleanup;
  }

  if (stack_push(&stack, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_push_40\n");
    goto cleanup;
  }

  int out = -999;

  if (stack_pop(&stack, &out) != 0 || out != 40) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_pop\n");
    goto cleanup;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_final_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  stack_destroy(&stack);
  return passed;
}

static bool test_stack_lifo(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: lifo_setup\n");
    return false;
  }

  bool passed = false;
  int out = -999;

  if (stack_push(&stack, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: lifo_push_10\n");
    goto cleanup;
  }

  if (stack_push(&stack, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: lifo_push_20\n");
    goto cleanup;
  }

  if (stack_push(&stack, &(int){30}) != 0 || stack_size(&stack) != 3) {
    fprintf(stderr, "FAIL: lifo_push_30\n");
    goto cleanup;
  }

  if (stack_peek(&stack, &out) != 0 || out != 30 || stack_size(&stack) != 3) {
    fprintf(stderr, "FAIL: lifo_peek\n");
    goto cleanup;
  }

  out = -999;

  if (stack_pop(&stack, &out) != 0 || out != 30 || stack_size(&stack) != 2) {
    fprintf(stderr, "FAIL: lifo_pop_30\n");
    goto cleanup;
  }

  if (stack_push(&stack, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: lifo_push_40\n");
    goto cleanup;
  }

  out = -999;

  if (stack_pop(&stack, &out) != 0 || out != 40) {
    fprintf(stderr, "FAIL: lifo_pop_40\n");
    goto cleanup;
  }

  out = -999;

  if (stack_pop(&stack, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: lifo_pop_20\n");
    goto cleanup;
  }

  out = -999;

  if (stack_pop(&stack, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: lifo_pop_10\n");
    goto cleanup;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: lifo_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  stack_destroy(&stack);
  return passed;
}

/* Integration tests */
static bool test_stack_generic_struct(void) {
  struct record {
    int id;
    double value;
  };

  struct stack stack = {0};

  if (stack_init(&stack, sizeof(struct record)) != 0) {
    fprintf(stderr, "FAIL: generic_struct_setup\n");
    return false;
  }

  bool passed = false;

  struct record value = {
      .id = 42,
      .value = 3.25,
  };

  if (stack_push(&stack, &value) != 0) {
    fprintf(stderr, "FAIL: generic_struct_push\n");
    goto cleanup;
  }

  value.id = 100;
  value.value = 9.5;

  struct record out = {0};

  if (stack_peek(&stack, &out) != 0 || out.id != 42 || out.value != 3.25) {
    fprintf(stderr, "FAIL: generic_struct_peek\n");
    goto cleanup;
  }

  if (stack_size(&stack) != 1) {
    fprintf(stderr, "FAIL: generic_struct_size\n");
    goto cleanup;
  }

  out = (struct record){0};

  if (stack_pop(&stack, &out) != 0 || out.id != 42 || out.value != 3.25) {
    fprintf(stderr, "FAIL: generic_struct_pop\n");
    goto cleanup;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: generic_struct_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  stack_destroy(&stack);
  return passed;
}

static bool test_stack_generic_pointer(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int *)) != 0) {
    fprintf(stderr, "FAIL: generic_pointer_setup\n");
    return false;
  }

  bool passed = false;

  int value = 42;
  int *ptr = &value;

  if (stack_push(&stack, &ptr) != 0) {
    fprintf(stderr, "FAIL: generic_pointer_push\n");
    goto cleanup;
  }

  ptr = NULL;

  int *out = NULL;

  if (stack_peek(&stack, &out) != 0 || out != &value || *out != 42) {
    fprintf(stderr, "FAIL: generic_pointer_peek\n");
    goto cleanup;
  }

  value = 100;

  out = NULL;

  if (stack_pop(&stack, &out) != 0 || out != &value || *out != 100) {
    fprintf(stderr, "FAIL: generic_pointer_pop\n");
    goto cleanup;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: generic_pointer_empty_state\n");
    goto cleanup;
  }
  passed = true;

cleanup:
  stack_destroy(&stack);
  return passed;
}

static bool test_stack_growth_and_lifo(void) {
  const size_t count = 100;
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(size_t)) != 0) {
    fprintf(stderr, "FAIL: growth_and_lifo_setup\n");
    return false;
  }

  bool passed = false;

  for (size_t i = 0; i < count; i++) {
    if (stack_push(&stack, &i) != 0) {
      fprintf(stderr, "FAIL: growth_and_lifo_push (i=%zu)\n", i);
      goto cleanup;
    }
  }

  if (stack_size(&stack) != count) {
    fprintf(stderr, "FAIL: growth_and_lifo_size\n");
    goto cleanup;
  }

  size_t out = count;

  if (stack_peek(&stack, &out) != 0 || out != count - 1) {
    fprintf(stderr, "FAIL: growth_and_lifo_peek\n");
    goto cleanup;
  }

  for (size_t i = count; i > 0; i--) {
    size_t expected = i - 1;
    out = count;

    if (stack_pop(&stack, &out) != 0 || out != expected) {
      fprintf(stderr, "FAIL: growth_and_lifo_pop (i=%zu)\n", i);
      goto cleanup;
    }
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: growth_and_lifo_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  stack_destroy(&stack);
  return passed;
}

static bool test_stack_destroy_and_reinitialize(void) {
  struct stack stack = {0};

  if (stack_init(&stack, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_setup_int\n");
    return false;
  }

  bool passed = false;

  if (stack_push(&stack, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_push_int\n");
    goto cleanup;
  }

  stack_destroy(&stack);

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_destroyed_state\n");
    return false;
  }

  if (stack_init(&stack, sizeof(double)) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_setup_double\n");
    return false;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_reinitialized_state\n");
    goto cleanup;
  }

  if (stack_push(&stack, &(double){3.25}) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_push_double\n");
    goto cleanup;
  }

  double out = 0.0;

  if (stack_peek(&stack, &out) != 0 || out != 3.25) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_peek\n");
    goto cleanup;
  }

  out = 0.0;

  if (stack_pop(&stack, &out) != 0 || out != 3.25) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_pop\n");
    goto cleanup;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  stack_destroy(&stack);
  return passed;
}

int main(void) {
  static const struct test_case tests[] = {
      /* Lifecycle */
      {"init_success", test_stack_init_success},
      {"init_null_stack", test_stack_init_null_stack},
      {"init_zero_element_size", test_stack_init_zero_element_size},
      {"destroy_null_stack", test_stack_destroy_null_stack},
      {"destroy_zero_initialized", test_stack_destroy_zero_initialized},
      {"destroy_repeated", test_stack_destroy_repeated},

      /* Queries */
      {"size_null_stack", test_stack_size_null_stack},
      {"is_empty_null_stack", test_stack_is_empty_null_stack},
      {"queries_zero_initialized", test_stack_queries_zero_initialized},

      /* Element access */
      {"peek_null_stack", test_stack_peek_null_stack},
      {"peek_null_out", test_stack_peek_null_out},
      {"peek_empty", test_stack_peek_empty},
      {"peek_success", test_stack_peek_success},

      /* Modifiers */
      {"push_null_stack", test_stack_push_null_stack},
      {"push_null_value", test_stack_push_null_value},
      {"push_success", test_stack_push_success},
      {"pop_null_stack", test_stack_pop_null_stack},
      {"pop_null_out", test_stack_pop_null_out},
      {"pop_empty", test_stack_pop_empty},
      {"pop_success", test_stack_pop_success},
      {"clear_null_stack", test_stack_clear_null_stack},
      {"clear_uninitialized_states", test_stack_clear_uninitialized_states},
      {"clear_empty", test_stack_clear_empty},
      {"clear_nonempty_and_reuse", test_stack_clear_nonempty_and_reuse},

      /* LIFO and state transitions */
      {"lifo", test_stack_lifo},

      /* Integration tests */
      {"generic_struct", test_stack_generic_struct},
      {"generic_pointer", test_stack_generic_pointer},
      {"growth_and_lifo", test_stack_growth_and_lifo},
      {"destroy_and_reinitialize", test_stack_destroy_and_reinitialize},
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
