#include "bitset.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Test case definition */
struct test_case {
  const char *name;
  bool (*run)(void);
};

/* Internal helpers */
static bool bitset_is_in_initial_state(const struct bitset *set,
                                       size_t expected_nbits,
                                       size_t expected_word_count) {
  if (set == NULL || set->words == NULL || set->nbits != expected_nbits) {
    return false;
  }

  for (size_t i = 0; i < expected_word_count; i++) {
    if (set->words[i] != 0) {
      return false;
    }
  }

  return true;
}

static bool bitset_is_in_zero_state(const struct bitset *set) {
  return set != NULL && set->words == NULL && set->nbits == 0;
}

/* Lifecycle */
static bool test_bitset_init_success(void) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  bool passed = bitset_is_in_initial_state(&set, 130, 3);

  bitset_destroy(&set);

  return passed;
}

static bool test_bitset_init_null_set(void) {
  return bitset_init(NULL, 130) == -1;
}

static bool test_bitset_init_zero_nbits(void) {
  struct bitset set = {
      .nbits = 100,
  };

  int ret = bitset_init(&set, 0);

  if (ret == 0) {
    bitset_destroy(&set);
    return false;
  }

  return ret == -1 && set.words == NULL && set.nbits == 100;
}

static bool test_bitset_destroy_null(void) {
  bitset_destroy(NULL);
  return true;
}

static bool test_bitset_destroy_zero_initialized(void) {
  struct bitset set = {0};

  bitset_destroy(&set);

  return bitset_is_in_zero_state(&set);
}

static bool test_bitset_destroy_repeated(void) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  bitset_destroy(&set);

  if (!bitset_is_in_zero_state(&set)) {
    return false;
  }

  bitset_destroy(&set);

  return bitset_is_in_zero_state(&set);
}

/* Queries */

/* Element access */

/* Single-bit modifiers */

/* Whole-bitset modifiers */

/* Set operations */

/* Set relations */

int main(void) {
  static const struct test_case tests[] = {
      /* Lifecycle */
      {"init_success", test_bitset_init_success},
      {"init_null_set", test_bitset_init_null_set},
      {"init_zero_nbits", test_bitset_init_zero_nbits},
      {"destroy_null", test_bitset_destroy_null},
      {"destroy_zero_initialized", test_bitset_destroy_zero_initialized},
      {"destroy_repeated", test_bitset_destroy_repeated},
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
