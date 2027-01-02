#include "bitset.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Function pointer type */
typedef int (*bit_modifier_fn)(struct bitset *, size_t);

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

static bool bitset_words_equal(const struct bitset *set,
                               const uint64_t *expected_words,
                               size_t expected_word_count) {
  if (set == NULL || set->words == NULL || expected_words == NULL) {
    return false;
  }

  size_t word_count = set->nbits / 64 + (set->nbits % 64 != 0);

  if (expected_word_count != word_count) {
    return false;
  }

  for (size_t i = 0; i < word_count; i++) {
    if (set->words[i] != expected_words[i]) {
      return false;
    }
  }

  return true;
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
static bool test_bitset_test_null_set(void) {
  bool out = true;
  return bitset_test(NULL, 0, &out) == -1 && out;
}

static bool test_bitset_test_null_out(void) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  bool passed = bitset_test(&set, 0, NULL) == -1 &&
                bitset_is_in_initial_state(&set, 130, 3);

  bitset_destroy(&set);
  return passed;
}

static bool test_bitset_test_out_of_range(void) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  set.words[0] = UINT64_C(0x8000000000000001);
  set.words[1] = UINT64_C(0x0000000000000001);
  set.words[2] = UINT64_C(0x0000000000000002);

  const uint64_t expected[] = {
      UINT64_C(0x8000000000000001),
      UINT64_C(0x0000000000000001),
      UINT64_C(0x0000000000000002),
  };

  bool out = true;

  bool passed = bitset_test(&set, 130, &out) == -1 &&
                out &&
                bitset_words_equal(&set, expected, 3) &&
                bitset_test(&set, SIZE_MAX, &out) == -1 &&
                out &&
                bitset_words_equal(&set, expected, 3);

  bitset_destroy(&set);
  return passed;
}

static bool test_bitset_test_success(void) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  static const struct {
    size_t index;
    bool expected;
  } cases[] = {
      {0, true},
      {1, false},
      {63, true},
      {64, true},
      {65, false},
      {128, false},
      {129, true},
  };

  set.words[0] = UINT64_C(0x8000000000000001);
  set.words[1] = UINT64_C(0x0000000000000001);
  set.words[2] = UINT64_C(0x0000000000000002);

  bool passed = true;

  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    bool out = !cases[i].expected;

    if (bitset_test(&set, cases[i].index, &out) != 0 ||
        out != cases[i].expected) {
      passed = false;
      break;
    }
  }

  bitset_destroy(&set);
  return passed;
}

/* Single-bit modifiers */
static bool check_modifier_null_set(bit_modifier_fn modify) {
  return modify(NULL, 0) == -1;
}

static bool check_modifier_out_of_range(bit_modifier_fn modify) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  set.words[0] = UINT64_C(0x8000000000000001);
  set.words[1] = UINT64_C(0x0000000000000001);
  set.words[2] = UINT64_C(0x0000000000000002);

  const uint64_t expected[] = {
      UINT64_C(0x8000000000000001),
      UINT64_C(0x0000000000000001),
      UINT64_C(0x0000000000000002),
  };

  bool passed = modify(&set, 130) == -1 &&
                bitset_words_equal(&set, expected, 3) &&
                modify(&set, SIZE_MAX) == -1 &&
                bitset_words_equal(&set, expected, 3);

  bitset_destroy(&set);
  return passed;
}

static bool test_bitset_set_null_set(void) {
  return check_modifier_null_set(bitset_set);
}

static bool test_bitset_set_out_of_range(void) {
  return check_modifier_out_of_range(bitset_set);
}

static bool test_bitset_set_success(void) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  set.words[0] = UINT64_C(0x8000000000000000);
  set.words[1] = UINT64_C(0x0000000000000001);
  set.words[2] = UINT64_C(0x0000000000000002);

  const uint64_t expected[] = {
      UINT64_C(0x8000000000000001),
      UINT64_C(0x0000000000000001),
      UINT64_C(0x0000000000000002),
  };

  bool passed = bitset_set(&set, 0) == 0 &&
                bitset_words_equal(&set, expected, 3) &&
                bitset_set(&set, 0) == 0 &&
                bitset_words_equal(&set, expected, 3);

  bitset_destroy(&set);
  return passed;
}

static bool test_bitset_reset_null_set(void) {
  return check_modifier_null_set(bitset_reset);
}

static bool test_bitset_reset_out_of_range(void) {
  return check_modifier_out_of_range(bitset_reset);
}

static bool test_bitset_reset_success(void) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  set.words[0] = UINT64_C(0x8000000000000001);
  set.words[1] = UINT64_C(0x0000000000000001);
  set.words[2] = UINT64_C(0x0000000000000002);

  const uint64_t expected[] = {
      UINT64_C(0x8000000000000000),
      UINT64_C(0x0000000000000001),
      UINT64_C(0x0000000000000002),
  };

  bool passed = bitset_reset(&set, 0) == 0 &&
                bitset_words_equal(&set, expected, 3) &&
                bitset_reset(&set, 0) == 0 &&
                bitset_words_equal(&set, expected, 3);

  bitset_destroy(&set);
  return passed;
}

static bool test_bitset_flip_null_set(void) {
  return check_modifier_null_set(bitset_flip);
}

static bool test_bitset_flip_out_of_range(void) {
  return check_modifier_out_of_range(bitset_flip);
}

static bool test_bitset_flip_success(void) {
  struct bitset set = {0};

  if (bitset_init(&set, 130) != 0) {
    return false;
  }

  set.words[0] = UINT64_C(0x8000000000000001);
  set.words[1] = UINT64_C(0x0000000000000001);
  set.words[2] = UINT64_C(0x0000000000000002);

  const uint64_t expected_first[] = {
      UINT64_C(0x8000000000000000),
      UINT64_C(0x0000000000000001),
      UINT64_C(0x0000000000000002),
  };

  const uint64_t expected_second[] = {
      UINT64_C(0x8000000000000001),
      UINT64_C(0x0000000000000001),
      UINT64_C(0x0000000000000002),
  };

  bool passed = bitset_flip(&set, 0) == 0 &&
                bitset_words_equal(&set, expected_first, 3) &&
                bitset_flip(&set, 0) == 0 &&
                bitset_words_equal(&set, expected_second, 3);

  bitset_destroy(&set);
  return passed;
}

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

      /* Queries */

      /* Element access */
      {"test_null_set", test_bitset_test_null_set},
      {"test_null_out", test_bitset_test_null_out},
      {"test_out_of_range", test_bitset_test_out_of_range},
      {"test_success", test_bitset_test_success},

      /* Single-bit modifiers */
      {"set_null_set", test_bitset_set_null_set},
      {"set_out_of_range", test_bitset_set_out_of_range},
      {"set_success", test_bitset_set_success},
      {"reset_null_set", test_bitset_reset_null_set},
      {"reset_out_of_range", test_bitset_reset_out_of_range},
      {"reset_success", test_bitset_reset_success},
      {"flip_null_set", test_bitset_flip_null_set},
      {"flip_out_of_range", test_bitset_flip_out_of_range},
      {"flip_success", test_bitset_flip_success},

      /* Whole-bitset modifiers */

      /* Set operations */

      /* Set relations */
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
