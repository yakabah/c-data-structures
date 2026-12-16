#include "slist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Internal helpers */
static bool slist_is_in_empty_state(const struct slist *list) {
  return list->head == NULL && list->tail == NULL && list->size == 0;
}

/* Lifecycle */
static bool test_slist_init(void) {
  bool all_passed = true;
  struct slist list;

  int ret = slist_init(&list);
  bool passed = ret == 0 && slist_is_in_empty_state(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_valid\n");
  } else {
    fprintf(stderr, "FAIL: init_valid\n");
  }

  ret = slist_init(NULL);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_null\n");
  } else {
    fprintf(stderr, "FAIL: init_null\n");
  }

  return all_passed;
}

static bool test_slist_destroy(void) {
  bool all_passed = true;

  slist_destroy(NULL);
  printf("PASS: destroy_null\n");

  struct slist list;
  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: destroy_setup\n");
    return false;
  }

  slist_destroy(&list);
  bool passed = slist_is_in_empty_state(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: destroy_empty\n");
  } else {
    fprintf(stderr, "FAIL: destroy_empty\n");
  }

  return all_passed;
}

static bool test_slist_destroy_nonempty(void) {
  struct slist list;

  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: destroy_nonempty_setup\n");
    return false;
  }
  if (slist_push_back(&list, 10) != 0 || slist_push_back(&list, 20) != 0) {
    fprintf(stderr, "FAIL: destroy_nonempty_setup\n");
    slist_destroy(&list);
    return false;
  }

  slist_destroy(&list);
  if (!slist_is_in_empty_state(&list)) {
    fprintf(stderr, "FAIL: destroy_nonempty\n");
    return false;
  }

  slist_destroy(&list);
  if (!slist_is_in_empty_state(&list)) {
    fprintf(stderr, "FAIL: destroy_nonempty\n");
    return false;
  }

  printf("PASS: destroy_nonempty\n");
  return true;
}

/* State */
static bool test_slist_size(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: size_setup\n");
    return false;
  }

  size_t ret = slist_size(&list);
  bool passed = ret == 0;
  all_passed &= passed;
  if (passed) {
    printf("PASS: size_empty\n");
  } else {
    fprintf(stderr, "FAIL: size_empty\n");
  }

  ret = slist_size(NULL);
  passed = ret == 0;
  all_passed &= passed;
  if (passed) {
    printf("PASS: size_null\n");
  } else {
    fprintf(stderr, "FAIL: size_null\n");
  }

  return all_passed;
}

static bool test_slist_is_empty(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: empty_setup\n");
    return false;
  }

  bool passed = slist_is_empty(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: empty_empty\n");
  } else {
    fprintf(stderr, "FAIL: empty_empty\n");
  }

  passed = slist_is_empty(NULL);
  all_passed &= passed;
  if (passed) {
    printf("PASS: empty_null\n");
  } else {
    fprintf(stderr, "FAIL: empty_null\n");
  }

  return all_passed;
}

static bool test_slist_queries_nonempty(void) {
  bool passed = false;
  struct slist list;

  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: queries_nonempty_setup\n");
    return false;
  }

  if (slist_push_back(&list, 10) != 0 || slist_push_back(&list, 20) != 0) {
    fprintf(stderr, "FAIL: queries_nonempty_setup\n");
    goto cleanup;
  }

  size_t ret = slist_size(&list);
  passed = ret == 2 && !slist_is_empty(&list);
  if (passed) {
    printf("PASS: queries_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: queries_nonempty\n");
  }

cleanup:
  slist_destroy(&list);
  return passed;
}

/* Modifiers */
static bool test_slist_push_front(void) {
  bool all_passed = true;
  int value = 10;
  int ret = slist_push_front(NULL, value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_null\n");
  } else {
    fprintf(stderr, "FAIL: push_front_null\n");
  }

  struct slist list;
  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: push_front_setup\n");
    return false;
  }

  value = 10;
  ret = slist_push_front(&list, value);
  passed =
      ret == 0 && list.head != NULL && list.head == list.tail && list.size == 1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_empty\n");
  } else {
    fprintf(stderr, "FAIL: push_front_empty\n");
    goto cleanup;
  }

  value = 20;
  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;
  ret = slist_push_front(&list, value);
  passed = ret == 0 &&
           list.head != NULL &&
           list.head != old_head &&
           list.tail == old_tail &&
           list.size == 2;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: push_front_nonempty\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_push_back(void) {
  bool all_passed = true;
  int value = 10;
  int ret = slist_push_back(NULL, value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_null\n");
  } else {
    fprintf(stderr, "FAIL: push_back_null\n");
  }

  struct slist list;
  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: push_back_setup\n");
    return false;
  }

  value = 10;
  ret = slist_push_back(&list, value);
  passed =
      ret == 0 && list.head != NULL && list.head == list.tail && list.size == 1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_empty\n");
  } else {
    fprintf(stderr, "FAIL: push_back_empty\n");
    goto cleanup;
  }

  value = 20;
  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;
  ret = slist_push_back(&list, value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail != NULL &&
           list.tail != old_tail &&
           list.size == 2;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: push_back_nonempty\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_pop_front(void) {
  bool all_passed = true;

  int out = 999;
  int ret = slist_pop_front(NULL, &out);
  bool passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_null_list\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_null_list\n");
  }

  struct slist list;

  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: pop_front_empty_setup\n");
    return false;
  }

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == -1 && out == 999 && slist_is_in_empty_state(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_empty\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_empty\n");
    goto cleanup;
  }

  if (slist_push_back(&list, 20) != 0 ||
      slist_push_front(&list, 10) != 0 ||
      slist_push_back(&list, 30) != 0) {
    fprintf(stderr, "FAIL: pop_front_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ret = slist_pop_front(&list, NULL);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_null_out\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_null_out\n");
    goto cleanup;
  }

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == 0 &&
           out == 10 &&
           list.head != NULL &&
           list.tail != NULL &&
           list.head != list.tail &&
           list.size == 2;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_3_to_2\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_3_to_2\n");
    goto cleanup;
  }

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == 0 &&
           out == 20 &&
           list.head != NULL &&
           list.head == list.tail &&
           list.size == 1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_2_to_1\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_2_to_1\n");
    goto cleanup;
  }

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == 0 && out == 30 && slist_is_in_empty_state(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_last\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_last\n");
    goto cleanup;
  }

  if (slist_push_front(&list, 20) != 0) {
    fprintf(stderr, "FAIL: pop_front_reuse_setup\n");
    all_passed = false;
    goto cleanup;
  }

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == 0 && out == 20 && slist_is_in_empty_state(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_reuse\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_reuse\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_clear(void) {
  bool all_passed = true;

  slist_clear(NULL);
  printf("PASS: clear_null\n");

  struct slist list;
  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: clear_setup\n");
    return false;
  }

  slist_clear(&list);
  bool passed = slist_is_in_empty_state(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_empty\n");
  } else {
    fprintf(stderr, "FAIL: clear_empty\n");
    return false;
  }

  if (slist_push_back(&list, 10) != 0 || slist_push_back(&list, 20) != 0) {
    fprintf(stderr, "FAIL: clear_setup\n");
    slist_destroy(&list);
    return false;
  }

  slist_clear(&list);
  passed = slist_is_in_empty_state(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: clear_nonempty\n");
    return false;
  }

  int ret = slist_push_back(&list, 30);
  passed =
      ret == 0 && list.head != NULL && list.head == list.tail && list.size == 1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_reuse\n");
  } else {
    fprintf(stderr, "FAIL: clear_reuse\n");
  }

  slist_destroy(&list);
  return all_passed;
}

/* Element access */
static bool test_slist_front(void) {
  bool all_passed = true;
  struct slist list;

  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: front_setup\n");
    return false;
  }

  int out = 999;
  int ret = slist_front(&list, &out);
  bool passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: front_empty\n");
  } else {
    fprintf(stderr, "FAIL: front_empty\n");
  }

  if (slist_push_back(&list, 20) != 0 ||
      slist_push_front(&list, 10) != 0 ||
      slist_push_back(&list, 30) != 0) {
    fprintf(stderr, "FAIL: front_setup\n");
    all_passed = false;
    goto cleanup;
  }

  out = 999;
  ret = slist_front(NULL, &out);
  passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: front_null_list\n");
  } else {
    fprintf(stderr, "FAIL: front_null_list\n");
  }

  ret = slist_front(&list, NULL);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: front_null_out\n");
  } else {
    fprintf(stderr, "FAIL: front_null_out\n");
  }

  out = 999;
  ret = slist_front(&list, &out);
  passed = ret == 0 && out == 10;
  all_passed &= passed;
  if (passed) {
    printf("PASS: front_valid\n");
  } else {
    fprintf(stderr, "FAIL: front_valid\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_back(void) {
  bool all_passed = true;
  struct slist list;

  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: back_setup\n");
    return false;
  }

  int out = 999;
  int ret = slist_back(&list, &out);
  bool passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: back_empty\n");
  } else {
    fprintf(stderr, "FAIL: back_empty\n");
  }

  if (slist_push_back(&list, 20) != 0 ||
      slist_push_front(&list, 10) != 0 ||
      slist_push_back(&list, 30) != 0) {
    fprintf(stderr, "FAIL: back_setup\n");
    all_passed = false;
    goto cleanup;
  }

  out = 999;
  ret = slist_back(NULL, &out);
  passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: back_null_list\n");
  } else {
    fprintf(stderr, "FAIL: back_null_list\n");
  }

  ret = slist_back(&list, NULL);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: back_null_out\n");
  } else {
    fprintf(stderr, "FAIL: back_null_out\n");
  }

  out = 999;
  ret = slist_back(&list, &out);
  passed = ret == 0 && out == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: back_valid\n");
  } else {
    fprintf(stderr, "FAIL: back_valid\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_get(void) {
  bool all_passed = true;

  struct slist list;

  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: get_setup\n");
    return false;
  }

  size_t index = 0;
  int out = 999;
  int ret = slist_get(&list, index, &out);
  bool passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_empty\n");
  } else {
    fprintf(stderr, "FAIL: get_empty\n");
  }

  index = 0;
  out = 999;
  ret = slist_get(NULL, index, &out);
  passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_null_list\n");
  } else {
    fprintf(stderr, "FAIL: get_null_list\n");
  }

  if (slist_push_back(&list, 20) != 0 ||
      slist_push_front(&list, 10) != 0 ||
      slist_push_back(&list, 30) != 0) {
    fprintf(stderr, "FAIL: get_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 0;
  ret = slist_get(&list, index, NULL);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_null_out\n");
  } else {
    fprintf(stderr, "FAIL: get_null_out\n");
  }

  index = 0;
  out = 999;
  ret = slist_get(&list, index, &out);
  passed = ret == 0 && out == 10;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_first\n");
  } else {
    fprintf(stderr, "FAIL: get_first\n");
  }

  index = 1;
  out = 999;
  ret = slist_get(&list, index, &out);
  passed = ret == 0 && out == 20;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_middle\n");
  } else {
    fprintf(stderr, "FAIL: get_middle\n");
  }

  index = 2;
  out = 999;
  ret = slist_get(&list, index, &out);
  passed = ret == 0 && out == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_last\n");
  } else {
    fprintf(stderr, "FAIL: get_last\n");
  }

  index = 3;
  out = 999;
  ret = slist_get(&list, index, &out);
  passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: get_out_of_range\n");
  }

  index = SIZE_MAX;
  out = 999;
  ret = slist_get(&list, index, &out);
  passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: get_max_index\n");
  } else {
    fprintf(stderr, "FAIL: get_max_index\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_set(void) {
  bool all_passed = true;
  struct slist list;

  if (slist_init(&list) != 0) {
    fprintf(stderr, "FAIL: set_setup\n");
    return false;
  }

  size_t index = 0;
  int value = 0;
  int ret = slist_set(&list, index, value);
  bool passed = ret == -1 && slist_is_in_empty_state(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_empty\n");
  } else {
    fprintf(stderr, "FAIL: set_empty\n");
  }

  index = 0;
  value = 0;
  ret = slist_set(NULL, index, value);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_null_list\n");
  } else {
    fprintf(stderr, "FAIL: set_null_list\n");
  }

  if (slist_push_back(&list, 20) != 0 ||
      slist_push_front(&list, 10) != 0 ||
      slist_push_back(&list, 30) != 0) {
    fprintf(stderr, "FAIL: set_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 0;
  value = 11;
  ret = slist_set(&list, index, value);
  int out = 999;
  passed = ret == 0 && slist_get(&list, index, &out) == 0 && out == 11;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_first\n");
  } else {
    fprintf(stderr, "FAIL: set_first\n");
  }

  const struct slist_node *old_head = list.head;
  const struct slist_node *old_tail = list.tail;
  size_t old_size = list.size;

  index = 1;
  value = 22;
  ret = slist_set(&list, index, value);
  out = 999;
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           slist_get(&list, 0, &out) == 0 &&
           out == 11 &&
           slist_get(&list, 1, &out) == 0 &&
           out == 22 &&
           slist_get(&list, 2, &out) == 0 &&
           out == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_middle\n");
  } else {
    fprintf(stderr, "FAIL: set_middle\n");
  }

  index = 2;
  value = 33;
  ret = slist_set(&list, index, value);
  out = 999;
  passed = ret == 0 && slist_get(&list, index, &out) == 0 && out == 33;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_last\n");
  } else {
    fprintf(stderr, "FAIL: set_last\n");
  }

  old_head = list.head;
  old_tail = list.tail;
  old_size = list.size;

  index = 3;
  value = 99;
  ret = slist_set(&list, index, value);
  out = 999;
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           slist_get(&list, 0, &out) == 0 &&
           out == 11 &&
           slist_get(&list, 1, &out) == 0 &&
           out == 22 &&
           slist_get(&list, 2, &out) == 0 &&
           out == 33;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: set_out_of_range\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

int main(void) {
  bool passed = test_slist_init();
  passed &= test_slist_destroy();
  passed &= test_slist_destroy_nonempty();

  passed &= test_slist_size();
  passed &= test_slist_is_empty();
  passed &= test_slist_queries_nonempty();

  passed &= test_slist_push_front();
  passed &= test_slist_push_back();
  passed &= test_slist_pop_front();
  passed &= test_slist_clear();

  passed &= test_slist_front();
  passed &= test_slist_back();
  passed &= test_slist_get();
  passed &= test_slist_set();

  if (!passed) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
