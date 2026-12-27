#include "queue.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct test_case {
  const char *name;
  bool (*run)(void);
};

/* Internal helper */
static bool queue_is_in_empty_state(const struct queue *queue) {
  return queue != NULL && queue_size(queue) == 0 && queue_is_empty(queue);
}

/* Lifecycle */
static bool test_queue_init_success(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_success_return_value\n");
    return false;
  }

  bool passed = queue_is_in_empty_state(&queue);

  if (!passed) {
    fprintf(stderr, "FAIL: init_success_empty_state\n");
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_init_null_queue(void) {
  if (queue_init(NULL, sizeof(int)) != -1) {
    fprintf(stderr, "FAIL: init_null_queue\n");
    return false;
  }

  return true;
}

static bool test_queue_init_zero_element_size(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_zero_element_size_setup\n");
    return false;
  }

  bool passed = false;

  if (queue_init(&queue, 0) != -1) {
    fprintf(stderr, "FAIL: init_zero_element_size_return_value\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: init_zero_element_size_empty_state\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: init_zero_element_size_enqueue\n");
    goto cleanup;
  }

  int out = 0;

  if (queue_dequeue(&queue, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: init_zero_element_size_dequeue\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: init_zero_element_size_final_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  queue_destroy(&queue);
  return passed;
}

static bool test_queue_init_element_size_overflow(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: init_element_size_overflow_setup\n");
    return false;
  }

  bool passed = false;

  if (queue_init(&queue, SIZE_MAX) != -1) {
    fprintf(stderr, "FAIL: init_element_size_overflow_return_value\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: init_element_size_overflow_empty_state\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: init_element_size_overflow_enqueue\n");
    goto cleanup;
  }

  int out = 0;

  if (queue_dequeue(&queue, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: init_element_size_overflow_dequeue\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: init_element_size_overflow_final_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  queue_destroy(&queue);
  return passed;
}

static bool test_queue_destroy_null_queue(void) {
  queue_destroy(NULL);
  return true;
}

static bool test_queue_destroy_repeated(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_repeated_setup\n");
    return false;
  }

  if (queue_enqueue(&queue, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: destroy_repeated_enqueue\n");
    queue_destroy(&queue);
    return false;
  }

  queue_destroy(&queue);
  queue_destroy(&queue);

  return true;
}

/* Queries */
static bool test_queue_size_null_queue(void) {
  if (queue_size(NULL) != 0) {
    fprintf(stderr, "FAIL: size_null_queue\n");
    return false;
  }

  return true;
}

static bool test_queue_is_empty_null_queue(void) {
  if (!queue_is_empty(NULL)) {
    fprintf(stderr, "FAIL: is_empty_null_queue\n");
    return false;
  }

  return true;
}

/* Element access */
static bool test_queue_peek_null_queue(void) {
  int out = -999;
  if (queue_peek(NULL, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: peek_null_queue\n");
    return false;
  }

  return true;
}

static bool test_queue_peek_null_out(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: peek_null_out_setup\n");
    return false;
  }

  if (queue_enqueue(&queue, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: peek_null_out_enqueue\n");
    queue_destroy(&queue);
    return false;
  }

  bool passed = true;

  if (queue_peek(&queue, NULL) != -1) {
    fprintf(stderr, "FAIL: peek_null_out\n");
    passed = false;
  }

  if (queue_size(&queue) != 1) {
    fprintf(stderr, "FAIL: peek_null_out_size\n");
    passed = false;
  }

  int out = 0;

  if (queue_peek(&queue, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: peek_null_out_peek\n");
    passed = false;
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_peek_empty(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: peek_empty_setup\n");
    return false;
  }

  bool passed = true;
  int out = -999;

  if (queue_peek(&queue, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: peek_empty\n");
    passed = false;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: peek_empty_empty_state\n");
    passed = false;
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_peek_success(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: peek_success_setup\n");
    return false;
  }

  if (queue_enqueue(&queue, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: peek_success_enqueue_first\n");
    queue_destroy(&queue);
    return false;
  }

  if (queue_enqueue(&queue, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: peek_success_enqueue_second\n");
    queue_destroy(&queue);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (queue_peek(&queue, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: peek_success_first\n");
    passed = false;
  }

  if (queue_size(&queue) != 2) {
    fprintf(stderr, "FAIL: peek_success_size_after_peek\n");
    passed = false;
  }

  out = -999;

  if (queue_peek(&queue, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: peek_success_peek_second\n");
    passed = false;
  }

  out = -999;

  if (queue_dequeue(&queue, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: peek_success_dequeue\n");
    passed = false;
  }

  if (queue_size(&queue) != 1) {
    fprintf(stderr, "FAIL: peek_success_size_after_dequeue\n");
    passed = false;
  }

  out = -999;

  if (queue_peek(&queue, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: peek_success_peek_third\n");
    passed = false;
  }

  queue_destroy(&queue);
  return passed;
}

/* Modifiers */
static bool test_queue_enqueue_null_queue(void) {
  int value = 42;
  if (queue_enqueue(NULL, &value) != -1) {
    fprintf(stderr, "FAIL: enqueue_null_queue\n");
    return false;
  }

  return true;
}

static bool test_queue_enqueue_null_value(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: enqueue_null_value_setup\n");
    return false;
  }

  if (queue_enqueue(&queue, &(int){42}) != 0) {
    fprintf(stderr, "FAIL: enqueue_null_value_enqueue\n");
    queue_destroy(&queue);
    return false;
  }

  bool passed = true;

  if (queue_enqueue(&queue, NULL) != -1) {
    fprintf(stderr, "FAIL: enqueue_null_value\n");
    passed = false;
  }

  if (queue_size(&queue) != 1) {
    fprintf(stderr, "FAIL: enqueue_null_value_size\n");
    passed = false;
  }

  int out = -999;

  if (queue_peek(&queue, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: enqueue_null_value_peek\n");
    passed = false;
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_enqueue_success(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: enqueue_success_setup\n");
    return false;
  }

  bool passed = true;

  int value = 42;

  if (queue_enqueue(&queue, &value) != 0) {
    fprintf(stderr, "FAIL: enqueue_success_return_value\n");
    queue_destroy(&queue);
    return false;
  }

  value = 100;

  if (queue_size(&queue) != 1) {
    fprintf(stderr, "FAIL: enqueue_success_size\n");
    passed = false;
  }

  if (queue_is_empty(&queue)) {
    fprintf(stderr, "FAIL: enqueue_success_empty_state\n");
    passed = false;
  }

  int out = 0;

  if (queue_peek(&queue, &out) != 0 || out != 42) {
    fprintf(stderr, "FAIL: enqueue_success_peek\n");
    passed = false;
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_dequeue_null_queue(void) {
  int out = -999;

  if (queue_dequeue(NULL, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: dequeue_null_queue\n");
    return false;
  }

  return true;
}

static bool test_queue_dequeue_null_out(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: dequeue_null_out_setup\n");
    return false;
  }

  if (queue_enqueue(&queue, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: dequeue_null_out_enqueue_first\n");
    queue_destroy(&queue);
    return false;
  }

  if (queue_enqueue(&queue, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: dequeue_null_out_enqueue_second\n");
    queue_destroy(&queue);
    return false;
  }

  bool passed = true;

  if (queue_dequeue(&queue, NULL) != 0) {
    fprintf(stderr, "FAIL: dequeue_null_out\n");
    passed = false;
  }

  if (queue_size(&queue) != 1) {
    fprintf(stderr, "FAIL: dequeue_null_out_size\n");
    passed = false;
  }

  int out = 0;

  if (queue_peek(&queue, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: dequeue_null_out_peek\n");
    passed = false;
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_dequeue_empty(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: dequeue_empty_setup\n");
    return false;
  }

  bool passed = true;
  int out = -999;

  if (queue_dequeue(&queue, &out) != -1 || out != -999) {
    fprintf(stderr, "FAIL: dequeue_empty\n");
    passed = false;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: dequeue_empty_empty_state\n");
    passed = false;
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_dequeue_success(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: dequeue_success_setup\n");
    return false;
  }

  if (queue_enqueue(&queue, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: dequeue_success_enqueue_first\n");
    queue_destroy(&queue);
    return false;
  }

  if (queue_enqueue(&queue, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: dequeue_success_enqueue_second\n");
    queue_destroy(&queue);
    return false;
  }

  bool passed = true;
  int out = -999;

  if (queue_dequeue(&queue, &out) != 0 || out != 10) {
    fprintf(stderr, "FAIL: dequeue_success_first\n");
    passed = false;
  }

  if (queue_size(&queue) != 1) {
    fprintf(stderr, "FAIL: dequeue_success_size\n");
    passed = false;
  }

  out = -999;

  if (queue_dequeue(&queue, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: dequeue_success_last\n");
    passed = false;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: dequeue_success_empty_state\n");
    passed = false;
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_clear_null_queue(void) {
  queue_clear(NULL);
  return true;
}

static bool test_queue_clear_empty(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_empty_setup\n");
    return false;
  }

  queue_clear(&queue);

  bool passed = queue_is_in_empty_state(&queue);

  if (!passed) {
    fprintf(stderr, "FAIL: clear_empty_empty_state\n");
  }

  queue_destroy(&queue);
  return passed;
}

static bool test_queue_clear_nonempty_and_reuse(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_setup\n");
    return false;
  }

  bool passed = false;

  if (queue_enqueue(&queue, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_enqueue_10\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_enqueue_20\n");
    goto cleanup;
  }

  queue_clear(&queue);

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_empty_state\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_enqueue_30\n");
    goto cleanup;
  }

  int out = -999;

  if (queue_dequeue(&queue, &out) != 0 || out != 30) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_dequeue\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: clear_nonempty_and_reuse_final_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  queue_destroy(&queue);
  return passed;
}

/* FIFO */
static bool test_queue_fifo(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: fifo_setup\n");
    return false;
  }

  bool passed = false;

  if (queue_enqueue(&queue, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: fifo_enqueue_10\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: fifo_enqueue_20\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(int){30}) != 0 || queue_size(&queue) != 3) {
    fprintf(stderr, "FAIL: fifo_enqueue_30\n");
    goto cleanup;
  }

  int out = -999;

  if (queue_dequeue(&queue, &out) != 0 ||
      out != 10 ||
      queue_size(&queue) != 2) {
    fprintf(stderr, "FAIL: fifo_dequeue_10\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: fifo_enqueue_40\n");
    goto cleanup;
  }

  out = -999;

  if (queue_peek(&queue, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: fifo_peek_20\n");
    goto cleanup;
  }

  out = -999;

  if (queue_dequeue(&queue, &out) != 0 || out != 20) {
    fprintf(stderr, "FAIL: fifo_dequeue_20\n");
    goto cleanup;
  }

  out = -999;

  if (queue_dequeue(&queue, &out) != 0 || out != 30) {
    fprintf(stderr, "FAIL: fifo_dequeue_30\n");
    goto cleanup;
  }

  out = -999;

  if (queue_dequeue(&queue, &out) != 0 || out != 40) {
    fprintf(stderr, "FAIL: fifo_dequeue_40\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: fifo_empty_before_reuse\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(int){50}) != 0) {
    fprintf(stderr, "FAIL: fifo_enqueue_50\n");
    goto cleanup;
  }

  out = -999;

  if (queue_dequeue(&queue, &out) != 0 || out != 50) {
    fprintf(stderr, "FAIL: fifo_dequeue_50\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: fifo_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  queue_destroy(&queue);
  return passed;
}

/* Generic elements */
static bool test_queue_generic_struct(void) {
  struct record {
    int id;
    double value;
  };

  struct queue queue = {0};

  if (queue_init(&queue, sizeof(struct record)) != 0) {
    fprintf(stderr, "FAIL: generic_struct_setup\n");
    return false;
  }

  bool passed = false;

  struct record value = {
      .id = 42,
      .value = 3.25,
  };

  if (queue_enqueue(&queue, &value) != 0) {
    fprintf(stderr, "FAIL: generic_struct_enqueue\n");
    goto cleanup;
  }

  value.id = 100;
  value.value = 9.5;

  struct record out = {0};

  if (queue_peek(&queue, &out) != 0 || out.id != 42 || out.value != 3.25) {
    fprintf(stderr, "FAIL: generic_struct_peek\n");
    goto cleanup;
  }

  if (queue_size(&queue) != 1) {
    fprintf(stderr, "FAIL: generic_struct_size\n");
    goto cleanup;
  }

  out = (struct record){0};

  if (queue_dequeue(&queue, &out) != 0 || out.id != 42 || out.value != 3.25) {
    fprintf(stderr, "FAIL: generic_struct_dequeue\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: generic_struct_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  queue_destroy(&queue);
  return passed;
}

static bool test_queue_generic_pointer(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int *)) != 0) {
    fprintf(stderr, "FAIL: generic_pointer_setup\n");
    return false;
  }

  bool passed = false;

  int a = 10;
  int b = 20;

  int *ptr = &a;

  if (queue_enqueue(&queue, &ptr) != 0) {
    fprintf(stderr, "FAIL: generic_pointer_enqueue\n");
    goto cleanup;
  }

  ptr = &b;

  int *out = NULL;

  if (queue_peek(&queue, &out) != 0 || out != &a || *out != 10) {
    fprintf(stderr, "FAIL: generic_pointer_peek\n");
    goto cleanup;
  }

  a = 100;

  out = NULL;

  if (queue_dequeue(&queue, &out) != 0 || out != &a || *out != 100) {
    fprintf(stderr, "FAIL: generic_pointer_dequeue\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: generic_pointer_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  queue_destroy(&queue);
  return passed;
}

/* Reinitialization */
static bool test_queue_destroy_and_reinitialize(void) {
  struct queue queue = {0};

  if (queue_init(&queue, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_init_int\n");
    return false;
  }

  bool passed = false;

  if (queue_enqueue(&queue, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_enqueue_int\n");
    goto cleanup;
  }

  queue_destroy(&queue);

  if (queue_init(&queue, sizeof(double)) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_init_double\n");
    return false;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_after_init\n");
    goto cleanup;
  }

  if (queue_enqueue(&queue, &(double){3.25}) != 0) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_enqueue_double\n");
    goto cleanup;
  }

  double out = 0.0;

  if (queue_dequeue(&queue, &out) != 0 || out != 3.25) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_dequeue_double\n");
    goto cleanup;
  }

  if (!queue_is_in_empty_state(&queue)) {
    fprintf(stderr, "FAIL: destroy_and_reinitialize_empty_state\n");
    goto cleanup;
  }

  passed = true;

cleanup:
  queue_destroy(&queue);
  return passed;
}

int main(void) {
  static const struct test_case tests[] = {
      /* Lifecycle */
      {"init_success", test_queue_init_success},
      {"init_null_queue", test_queue_init_null_queue},
      {"init_zero_element_size", test_queue_init_zero_element_size},
      {"init_element_size_overflow", test_queue_init_element_size_overflow},
      {"destroy_null_queue", test_queue_destroy_null_queue},
      {"destroy_repeated", test_queue_destroy_repeated},

      /* Queries */
      {"size_null_queue", test_queue_size_null_queue},
      {"is_empty_null_queue", test_queue_is_empty_null_queue},

      /* Element access */
      {"peek_null_queue", test_queue_peek_null_queue},
      {"peek_null_out", test_queue_peek_null_out},
      {"peek_empty", test_queue_peek_empty},
      {"peek_success", test_queue_peek_success},

      /* Modifiers */
      {"enqueue_null_queue", test_queue_enqueue_null_queue},
      {"enqueue_null_value", test_queue_enqueue_null_value},
      {"enqueue_success", test_queue_enqueue_success},
      {"dequeue_null_queue", test_queue_dequeue_null_queue},
      {"dequeue_null_out", test_queue_dequeue_null_out},
      {"dequeue_empty", test_queue_dequeue_empty},
      {"dequeue_success", test_queue_dequeue_success},
      {"clear_null_queue", test_queue_clear_null_queue},
      {"clear_empty", test_queue_clear_empty},
      {"clear_nonempty_and_reuse", test_queue_clear_nonempty_and_reuse},

      /* FIFO */
      {"fifo", test_queue_fifo},

      /* Generic elements */
      {"generic_struct", test_queue_generic_struct},
      {"generic_pointer", test_queue_generic_pointer},

      /* Reinitialization */
      {"destroy_and_reinitialize", test_queue_destroy_and_reinitialize},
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
