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

  bool passed = true;

  if (stack_init(&stack, 0) != -1) {
    fprintf(stderr, "FAIL: init_zero_element_size_return_value\n");
    passed = false;
  }

  if (!stack_is_in_empty_state(&stack)) {
    fprintf(stderr, "FAIL: init_zero_element_size_empty_state\n");
    passed = false;
  }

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
