#include "slist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Internal helpers */
static bool slist_is_in_empty_state(const struct slist *list,
                                    size_t expected_element_size) {
  return list != NULL &&
         list->head == NULL &&
         list->tail == NULL &&
         list->size == 0 &&
         list->element_size == expected_element_size;
}

static bool slist_int_values_equal(struct slist *list, const int *expected,
                                   size_t count) {
  if (list == NULL ||
      (expected == NULL && count != 0) ||
      list->size != count ||
      list->element_size != sizeof(int)) {
    return false;
  }

  struct slist_node *current = slist_begin(list);
  const struct slist_node *last = NULL;

  for (size_t i = 0; i < count; i++) {
    int out;
    if (slist_node_get(current, &out) != 0) {
      return false;
    }

    if (out != expected[i]) {
      return false;
    }

    last = current;
    current = slist_next(current);
  }

  return current == slist_end(list) && last == list->tail;
}

/* Lifecycle */
static bool test_slist_init(void) {
  bool all_passed = true;
  struct slist list;

  int ret = slist_init(&list, sizeof(int));
  bool passed = ret == 0 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_valid\n");
  } else {
    fprintf(stderr, "FAIL: init_valid\n");
  }

  ret = slist_init(NULL, sizeof(int));
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_null\n");
  } else {
    fprintf(stderr, "FAIL: init_null\n");
  }

  struct slist unchanged = {
      .element_size = sizeof(int),
  };

  ret = slist_init(&unchanged, 0);
  passed = ret == -1 && slist_is_in_empty_state(&unchanged, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_zero_element_size\n");
  } else {
    fprintf(stderr, "FAIL: init_zero_element_size\n");
  }

  ret = slist_init(&unchanged, SIZE_MAX);
  passed = ret == -1 && slist_is_in_empty_state(&unchanged, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_size_overflow\n");
  } else {
    fprintf(stderr, "FAIL: init_size_overflow\n");
  }

  return all_passed;
}

static bool test_slist_destroy(void) {
  bool all_passed = true;

  slist_destroy(NULL);
  printf("PASS: destroy_null\n");

  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_setup\n");
    return false;
  }

  slist_destroy(&list);
  bool passed = slist_is_in_empty_state(&list, 0);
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

  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_nonempty_setup\n");
    return false;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: destroy_nonempty_setup\n");
    slist_destroy(&list);
    return false;
  }

  slist_destroy(&list);
  if (!slist_is_in_empty_state(&list, 0)) {
    fprintf(stderr, "FAIL: destroy_nonempty\n");
    return false;
  }

  slist_destroy(&list);
  if (!slist_is_in_empty_state(&list, 0)) {
    fprintf(stderr, "FAIL: destroy_repeated\n");
    return false;
  }

  printf("PASS: destroy_nonempty\n");
  return true;
}

/* State */
static bool test_slist_size(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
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
  if (slist_init(&list, sizeof(int)) != 0) {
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

  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: queries_nonempty_setup\n");
    return false;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0) {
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
  int ret = slist_push_front(NULL, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_null\n");
  } else {
    fprintf(stderr, "FAIL: push_front_null\n");
  }

  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_front_setup\n");
    return false;
  }

  ret = slist_push_front(&list, NULL);
  passed = ret == -1 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_null_value\n");
  } else {
    fprintf(stderr, "FAIL: push_front_null_value\n");
    goto cleanup;
  }

  const int expected[] = {10};

  ret = slist_push_front(&list, &value);
  passed = ret == 0 &&
           list.head != NULL &&
           list.head == list.tail &&
           slist_int_values_equal(&list, expected, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_empty\n");
  } else {
    fprintf(stderr, "FAIL: push_front_empty\n");
    goto cleanup;
  }

  const int expected_nonempty[] = {20, 10};

  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;
  value = 20;
  ret = slist_push_front(&list, &value);
  passed = ret == 0 &&
           list.head != NULL &&
           list.head != old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected_nonempty, 2);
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
  int ret = slist_push_back(NULL, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_null\n");
  } else {
    fprintf(stderr, "FAIL: push_back_null\n");
  }

  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_back_setup\n");
    return false;
  }

  ret = slist_push_back(&list, NULL);
  passed = ret == -1 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_null_value\n");
  } else {
    fprintf(stderr, "FAIL: push_back_null_value\n");
    goto cleanup;
  }

  const int expected[] = {10};

  ret = slist_push_back(&list, &value);
  passed = ret == 0 &&
           list.head != NULL &&
           list.head == list.tail &&
           slist_int_values_equal(&list, expected, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_empty\n");
  } else {
    fprintf(stderr, "FAIL: push_back_empty\n");
    goto cleanup;
  }

  const int expected_nonempty[] = {10, 20};

  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;
  value = 20;
  ret = slist_push_back(&list, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail != NULL &&
           list.tail != old_tail &&
           slist_int_values_equal(&list, expected_nonempty, 2);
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

  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_front_empty_setup\n");
    return false;
  }

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed =
      ret == -1 && out == 999 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_empty\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_empty\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: pop_front_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected_3_to_2[] = {20, 30};

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == 0 &&
           out == 10 &&
           list.head != NULL &&
           list.tail != NULL &&
           list.head != list.tail &&
           slist_int_values_equal(&list, expected_3_to_2, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_3_to_2\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_3_to_2\n");
    goto cleanup;
  }

  const int expected_2_to_1[] = {30};

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == 0 &&
           out == 20 &&
           list.head != NULL &&
           list.head == list.tail &&
           slist_int_values_equal(&list, expected_2_to_1, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_2_to_1\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_2_to_1\n");
    goto cleanup;
  }

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == 0 && out == 30 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_last\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_last\n");
    goto cleanup;
  }

  if (slist_push_front(&list, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: pop_front_reuse_setup\n");
    all_passed = false;
    goto cleanup;
  }

  out = 999;
  ret = slist_pop_front(&list, &out);
  passed = ret == 0 && out == 20 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_reuse\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_reuse\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: pop_front_discard_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ret = slist_pop_front(&list, NULL);
  passed = ret == 0 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_discard\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_discard\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_pop_back(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_back_setup\n");
    return false;
  }

  int out = 999;
  int ret = slist_pop_back(NULL, &out);
  bool passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_null_list\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_null_list\n");
    goto cleanup;
  }

  out = 999;
  ret = slist_pop_back(&list, &out);
  passed =
      ret == -1 && out == 999 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_empty\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_empty\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: pop_back_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct slist_node *old_head = list.head;

  out = 999;
  int back_value = 999;

  const int expected_3_to_2[] = {10, 20};
  ret = slist_pop_back(&list, &out);
  passed = ret == 0 &&
           out == 30 &&
           list.head == old_head &&
           list.tail != NULL &&
           slist_int_values_equal(&list, expected_3_to_2, 2) &&
           slist_back(&list, &back_value) == 0 &&
           back_value == 20;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_3_to_2\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_3_to_2\n");
    goto cleanup;
  }

  out = 999;
  const int expected_2_to_1[] = {10};

  ret = slist_pop_back(&list, &out);
  passed = ret == 0 &&
           out == 20 &&
           list.head == old_head &&
           list.head == list.tail &&
           slist_int_values_equal(&list, expected_2_to_1, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_2_to_1\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_2_to_1\n");
    goto cleanup;
  }

  out = 999;
  ret = slist_pop_back(&list, &out);
  passed = ret == 0 && out == 10 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_last\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_last\n");
    goto cleanup;
  }

  const int expected[] = {40};

  if (slist_push_back(&list, &(int){40}) != 0 ||
      slist_push_back(&list, &(int){50}) != 0) {
    fprintf(stderr, "FAIL: pop_back_discard_setup\n");
    all_passed = false;
    goto cleanup;
  }

  old_head = list.head;

  ret = slist_pop_back(&list, NULL);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_head &&
           slist_int_values_equal(&list, expected, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_discard\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_discard\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_insert(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: insert_setup\n");
    return false;
  }

  size_t index = 0;
  int value = 99;
  int ret = slist_insert(NULL, index, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_null_list\n");
  } else {
    fprintf(stderr, "FAIL: insert_null_list\n");
  }

  ret = slist_insert(&list, 0, NULL);
  passed = ret == -1 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_null_value\n");
  } else {
    fprintf(stderr, "FAIL: insert_null_value\n");
    goto cleanup;
  }

  index = 0;
  value = 20;
  const int expected_empty[] = {20};
  ret = slist_insert(&list, index, &value);
  passed = ret == 0 &&
           list.head != NULL &&
           list.head == list.tail &&
           slist_int_values_equal(&list, expected_empty, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_empty\n");
  } else {
    fprintf(stderr, "FAIL: insert_empty\n");
    goto cleanup;
  }

  index = 0;
  value = 10;
  const int expected_front[] = {10, 20};
  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;
  ret = slist_insert(&list, index, &value);
  passed = ret == 0 &&
           list.head != old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected_front, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_front\n");
  } else {
    fprintf(stderr, "FAIL: insert_front\n");
    goto cleanup;
  }

  index = 1;
  value = 15;
  const int expected_middle[] = {10, 15, 20};
  old_head = list.head;
  old_tail = list.tail;
  ret = slist_insert(&list, index, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected_middle, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_middle\n");
  } else {
    fprintf(stderr, "FAIL: insert_middle\n");
    goto cleanup;
  }

  index = 3;
  value = 30;
  const int expected_back[] = {10, 15, 20, 30};
  old_head = list.head;
  old_tail = list.tail;
  ret = slist_insert(&list, index, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail != NULL &&
           list.tail != old_tail &&
           slist_int_values_equal(&list, expected_back, 4);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_back\n");
  } else {
    fprintf(stderr, "FAIL: insert_back\n");
    goto cleanup;
  }

  index = 5;
  value = 99;
  old_head = list.head;
  old_tail = list.tail;
  ret = slist_insert(&list, index, &value);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected_back, 4);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: insert_out_of_range\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_erase(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: erase_setup\n");
    return false;
  }

  size_t index = 0;
  int out = 999;
  int ret = slist_erase(NULL, index, &out);
  bool passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_null_list\n");
  } else {
    fprintf(stderr, "FAIL: erase_null_list\n");
    goto cleanup;
  }

  index = 0;
  out = 999;
  ret = slist_erase(&list, index, &out);
  passed =
      ret == -1 && out == 999 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_empty\n");
  } else {
    fprintf(stderr, "FAIL: erase_empty\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0 ||
      slist_push_back(&list, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: erase_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected[] = {10, 20, 30, 40};

  index = 4;
  out = 999;
  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;

  ret = slist_erase(&list, index, &out);
  passed = ret == -1 &&
           out == 999 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected, 4);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: erase_out_of_range\n");
    goto cleanup;
  }

  index = 1;
  out = 999;
  old_head = list.head;
  old_tail = list.tail;
  const int expected_middle[] = {10, 30, 40};
  ret = slist_erase(&list, index, &out);
  passed = ret == 0 &&
           out == 20 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected_middle, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_middle\n");
  } else {
    fprintf(stderr, "FAIL: erase_middle\n");
    goto cleanup;
  }

  index = 2;
  out = 999;
  old_head = list.head;
  const int expected_back[] = {10, 30};
  int back_value = 999;

  ret = slist_erase(&list, index, &out);
  passed = ret == 0 &&
           out == 40 &&
           list.head == old_head &&
           list.tail != NULL &&
           slist_int_values_equal(&list, expected_back, 2) &&
           slist_back(&list, &back_value) == 0 &&
           back_value == 30;
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_back\n");
  } else {
    fprintf(stderr, "FAIL: erase_back\n");
    goto cleanup;
  }

  index = 0;
  out = 999;
  old_tail = list.tail;
  const int expected_front[] = {30};

  ret = slist_erase(&list, index, &out);
  passed = ret == 0 &&
           out == 10 &&
           list.head == old_tail &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected_front, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_front\n");
  } else {
    fprintf(stderr, "FAIL: erase_front\n");
    goto cleanup;
  }

  index = 0;
  out = 999;
  ret = slist_erase(&list, index, &out);
  passed = ret == 0 && out == 30 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_last\n");
  } else {
    fprintf(stderr, "FAIL: erase_last\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: erase_discard_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 1;
  const int expected_discard[] = {10, 30};
  old_head = list.head;
  old_tail = list.tail;

  ret = slist_erase(&list, index, NULL);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected_discard, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_discard\n");
  } else {
    fprintf(stderr, "FAIL: erase_discard\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_insert_after(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: insert_after_setup\n");
    return false;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: insert_after_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct slist_node *node = slist_node_at(&list, 1);
  if (node == NULL) {
    fprintf(stderr, "FAIL: insert_after_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;

  int value = 99;
  const int expected[] = {10, 20, 30};

  int ret = slist_insert_after(NULL, node, &value);
  bool passed = ret == -1 &&
                list.head == old_head &&
                list.tail == old_tail &&
                slist_int_values_equal(&list, expected, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_after_null_list\n");
  } else {
    fprintf(stderr, "FAIL: insert_after_null_list\n");
    goto cleanup;
  }

  value = 99;
  ret = slist_insert_after(&list, NULL, &value);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_after_null_node\n");
  } else {
    fprintf(stderr, "FAIL: insert_after_null_node\n");
    goto cleanup;
  }

  ret = slist_insert_after(&list, node, NULL);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_after_null_value\n");
  } else {
    fprintf(stderr, "FAIL: insert_after_null_value\n");
    goto cleanup;
  }

  value = 99;
  struct slist_node *old_next = slist_next(node);
  const int expected_middle[] = {10, 20, 99, 30};

  ret = slist_insert_after(&list, node, &value);
  struct slist_node *new_node = slist_next(node);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           new_node != NULL &&
           new_node != old_next &&
           slist_next(new_node) == old_next &&
           slist_int_values_equal(&list, expected_middle, 4);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_after_middle\n");
  } else {
    fprintf(stderr, "FAIL: insert_after_middle\n");
    goto cleanup;
  }

  value = 40;
  old_head = list.head;
  old_tail = list.tail;
  node = old_tail;
  const int expected_tail[] = {10, 20, 99, 30, 40};

  ret = slist_insert_after(&list, node, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail != NULL &&
           list.tail != old_tail &&
           slist_next(old_tail) == list.tail &&
           slist_int_values_equal(&list, expected_tail, 5);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_after_tail\n");
  } else {
    fprintf(stderr, "FAIL: insert_after_tail\n");
    goto cleanup;
  }

  slist_clear(&list);

  if (slist_push_back(&list, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: insert_after_setup\n");
    all_passed = false;
    goto cleanup;
  }

  value = 20;
  old_head = list.head;
  old_tail = list.tail;
  node = old_tail;
  const int expected_single[] = {10, 20};

  ret = slist_insert_after(&list, node, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail != NULL &&
           list.tail != old_tail &&
           slist_next(old_tail) == list.tail &&
           slist_int_values_equal(&list, expected_single, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: insert_after_single\n");
  } else {
    fprintf(stderr, "FAIL: insert_after_single\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_erase_after(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: erase_after_setup\n");
    return false;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0 ||
      slist_push_back(&list, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: erase_after_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct slist_node *node = slist_node_at(&list, 1);
  if (node == NULL) {
    fprintf(stderr, "FAIL: erase_after_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;
  const int expected[] = {10, 20, 30, 40};
  int out = 999;

  int ret = slist_erase_after(NULL, node, &out);
  bool passed = ret == -1 &&
                out == 999 &&
                list.head == old_head &&
                list.tail == old_tail &&
                slist_int_values_equal(&list, expected, 4);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_after_null_list\n");
  } else {
    fprintf(stderr, "FAIL: erase_after_null_list\n");
    goto cleanup;
  }

  out = 999;
  old_head = list.head;
  old_tail = list.tail;

  ret = slist_erase_after(&list, NULL, &out);
  passed = ret == -1 &&
           out == 999 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected, 4);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_after_null_node\n");
  } else {
    fprintf(stderr, "FAIL: erase_after_null_node\n");
    goto cleanup;
  }

  out = 999;
  old_head = list.head;
  old_tail = list.tail;

  ret = slist_erase_after(&list, list.tail, &out);
  passed = ret == -1 &&
           out == 999 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected, 4);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_after_no_successor\n");
  } else {
    fprintf(stderr, "FAIL: erase_after_no_successor\n");
    goto cleanup;
  }

  out = 999;
  old_head = list.head;
  old_tail = list.tail;
  const int expected_middle[] = {10, 20, 40};

  ret = slist_erase_after(&list, node, &out);
  passed = ret == 0 &&
           out == 30 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_next(node) == old_tail &&
           slist_int_values_equal(&list, expected_middle, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_after_middle\n");
  } else {
    fprintf(stderr, "FAIL: erase_after_middle\n");
    goto cleanup;
  }

  out = 999;
  old_head = list.head;
  const int expected_tail[] = {10, 20};

  ret = slist_erase_after(&list, node, &out);
  passed = ret == 0 &&
           out == 40 &&
           list.head == old_head &&
           list.tail == node &&
           slist_int_values_equal(&list, expected_tail, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_after_tail\n");
  } else {
    fprintf(stderr, "FAIL: erase_after_tail\n");
    goto cleanup;
  }

  out = 999;
  node = list.head;
  old_head = list.head;
  const int expected_2_to_1[] = {10};

  ret = slist_erase_after(&list, node, &out);
  passed = ret == 0 &&
           out == 20 &&
           list.head == old_head &&
           list.tail == old_head &&
           slist_int_values_equal(&list, expected_2_to_1, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_after_2_to_1\n");
  } else {
    fprintf(stderr, "FAIL: erase_after_2_to_1\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: erase_after_discard_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected_discard[] = {10};
  old_head = list.head;

  ret = slist_erase_after(&list, node, NULL);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_head &&
           slist_int_values_equal(&list, expected_discard, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: erase_after_discard\n");
  } else {
    fprintf(stderr, "FAIL: erase_after_discard\n");
    goto cleanup;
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
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_setup\n");
    return false;
  }

  slist_clear(&list);
  bool passed = slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_empty\n");
  } else {
    fprintf(stderr, "FAIL: clear_empty\n");
    return false;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: clear_setup\n");
    slist_destroy(&list);
    return false;
  }

  slist_clear(&list);
  passed = slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: clear_nonempty\n");
    return false;
  }

  const int expected[] = {30};
  int ret = slist_push_back(&list, &(int){30});
  passed = ret == 0 &&
           list.head != NULL &&
           list.head == list.tail &&
           slist_int_values_equal(&list, expected, 1);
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

  if (slist_init(&list, sizeof(int)) != 0) {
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

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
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

  if (slist_init(&list, sizeof(int)) != 0) {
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

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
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

  if (slist_init(&list, sizeof(int)) != 0) {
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

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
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

  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: set_setup\n");
    return false;
  }

  size_t index = 0;
  int value = 0;
  int ret = slist_set(&list, index, &value);
  bool passed = ret == -1 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_empty\n");
  } else {
    fprintf(stderr, "FAIL: set_empty\n");
  }

  index = 0;
  value = 0;
  ret = slist_set(NULL, index, &value);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_null_list\n");
  } else {
    fprintf(stderr, "FAIL: set_null_list\n");
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: set_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected[] = {10, 20, 30};

  index = 1;
  ret = slist_set(&list, index, NULL);
  passed = ret == -1 && slist_int_values_equal(&list, expected, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: set_null_value\n");
  } else {
    fprintf(stderr, "FAIL: set_null_value\n");
  }

  index = 0;
  value = 11;
  ret = slist_set(&list, index, &value);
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
  ret = slist_set(&list, index, &value);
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
  ret = slist_set(&list, index, &value);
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
  ret = slist_set(&list, index, &value);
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

/* Traversal and node access */
static bool test_slist_begin(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: begin_setup\n");
    return false;
  }

  struct slist_node *node = slist_begin(NULL);
  bool passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: begin_null\n");
  } else {
    fprintf(stderr, "FAIL: begin_null\n");
  }

  node = slist_begin(&list);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: begin_empty\n");
  } else {
    fprintf(stderr, "FAIL: begin_empty\n");
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: begin_setup\n");
    all_passed = false;
    goto cleanup;
  }

  node = slist_begin(&list);
  passed = node != NULL && node == list.head;
  all_passed &= passed;
  if (passed) {
    printf("PASS: begin_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: begin_nonempty\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_end(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: end_setup\n");
    return false;
  }

  struct slist_node *node = slist_end(NULL);
  bool passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: end_null\n");
  } else {
    fprintf(stderr, "FAIL: end_null\n");
  }

  node = slist_end(&list);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: end_empty\n");
  } else {
    fprintf(stderr, "FAIL: end_empty\n");
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: end_setup\n");
    all_passed = false;
    goto cleanup;
  }

  node = slist_end(&list);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: end_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: end_nonempty\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_next(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: next_setup\n");
    return false;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: next_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct slist_node *node = slist_next(NULL);
  bool passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: next_null\n");
  } else {
    fprintf(stderr, "FAIL: next_null\n");
  }

  node = slist_next(list.head);
  passed = node != NULL && node == list.tail;
  all_passed &= passed;
  if (passed) {
    printf("PASS: next_successor\n");
  } else {
    fprintf(stderr, "FAIL: next_successor\n");
  }

  node = slist_next(list.tail);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: next_tail\n");
  } else {
    fprintf(stderr, "FAIL: next_tail\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_node_at(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: node_at_setup\n");
    return false;
  }

  size_t index = 0;
  struct slist_node *node = slist_node_at(NULL, index);
  bool passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_at_null_list\n");
  } else {
    fprintf(stderr, "FAIL: node_at_null_list\n");
    goto cleanup;
  }

  index = 0;
  node = slist_node_at(&list, index);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_at_empty\n");
  } else {
    fprintf(stderr, "FAIL: node_at_empty\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: node_at_setup\n");
    all_passed = false;
    goto cleanup;
  }

  index = 0;
  node = slist_node_at(&list, index);
  passed = node != NULL && node == list.head;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_at_first\n");
  } else {
    fprintf(stderr, "FAIL: node_at_first\n");
    goto cleanup;
  }

  index = 1;
  node = slist_node_at(&list, index);
  passed = node != NULL && node == slist_next(list.head);
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_at_middle\n");
  } else {
    fprintf(stderr, "FAIL: node_at_middle\n");
    goto cleanup;
  }

  index = 2;
  node = slist_node_at(&list, index);
  passed = node != NULL && node == list.tail;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_at_last\n");
  } else {
    fprintf(stderr, "FAIL: node_at_last\n");
    goto cleanup;
  }

  index = 3;
  node = slist_node_at(&list, index);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_at_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: node_at_out_of_range\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_node_get(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: node_get_setup\n");
    return false;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: node_get_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const struct slist_node *node = slist_node_at(&list, 1);
  if (node == NULL) {
    fprintf(stderr, "FAIL: node_get_setup\n");
    all_passed = false;
    goto cleanup;
  }

  int out = 999;
  int ret = slist_node_get(NULL, &out);
  bool passed = ret == -1 && out == 999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_get_null_node\n");
  } else {
    fprintf(stderr, "FAIL: node_get_null_node\n");
  }

  ret = slist_node_get(list.head, NULL);
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_get_null_out\n");
  } else {
    fprintf(stderr, "FAIL: node_get_null_out\n");
  }

  out = 999;
  ret = slist_node_get(node, &out);
  passed = ret == 0 && out == 20;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_get_valid\n");
  } else {
    fprintf(stderr, "FAIL: node_get_valid\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_node_set(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: node_set_setup\n");
    return false;
  }

  if (slist_push_back(&list, &(int){10}) != 0 ||
      slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: node_set_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct slist_node *node = slist_node_at(&list, 1);
  if (node == NULL) {
    fprintf(stderr, "FAIL: node_set_setup\n");
    all_passed = false;
    goto cleanup;
  }

  int value = 99;
  int ret = slist_node_set(NULL, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_set_null_node\n");
  } else {
    fprintf(stderr, "FAIL: node_set_null_node\n");
  }

  const int expected_unchanged[] = {10, 20, 30};

  ret = slist_node_set(node, NULL);
  passed = ret == -1 && slist_int_values_equal(&list, expected_unchanged, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_set_null_value\n");
  } else {
    fprintf(stderr, "FAIL: node_set_null_value\n");
  }

  value = 99;
  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;
  struct slist_node *old_next = slist_next(node);
  size_t old_size = list.size;
  const int expected[] = {10, 99, 30};

  ret = slist_node_set(node, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           slist_next(list.head) == node &&
           slist_next(node) == old_next &&
           slist_int_values_equal(&list, expected, 3);
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_set_valid\n");
  } else {
    fprintf(stderr, "FAIL: node_set_valid\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

/* Search and callback-based traversal */
static bool int_equal(const void *lhs, const void *rhs) {
  int a;
  int b;

  memcpy(&a, lhs, sizeof(a));
  memcpy(&b, rhs, sizeof(b));

  return a == b;
}

static bool test_slist_find(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: find_setup\n");
    return false;
  }

  int value = 99;

  struct slist_node *node = slist_find(NULL, &value, int_equal);
  bool passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_null_list\n");
  } else {
    fprintf(stderr, "FAIL: find_null_list\n");
    goto cleanup;
  }

  value = 99;

  node = slist_find(&list, &value, int_equal);
  passed = node == NULL && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_empty\n");
  } else {
    fprintf(stderr, "FAIL: find_empty\n");
    goto cleanup;
  }

  const int expected[] = {10, 20, 30, 20, 50};
  const size_t count = sizeof(expected) / sizeof(expected[0]);

  for (size_t i = 0; i < count; i++) {
    if (slist_push_back(&list, &expected[i]) != 0) {
      fprintf(stderr, "FAIL: find_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  node = slist_find(&list, NULL, int_equal);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_null_value\n");
  } else {
    fprintf(stderr, "FAIL: find_null_value\n");
    goto cleanup;
  }

  node = slist_find(&list, &value, NULL);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_null_equal\n");
  } else {
    fprintf(stderr, "FAIL: find_null_equal\n");
    goto cleanup;
  }

  value = 10;
  node = slist_find(&list, &value, int_equal);
  passed = node != NULL && node == list.head;
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_first\n");
  } else {
    fprintf(stderr, "FAIL: find_first\n");
    goto cleanup;
  }

  value = 30;
  node = slist_find(&list, &value, int_equal);
  passed = node != NULL && node == slist_node_at(&list, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_middle\n");
  } else {
    fprintf(stderr, "FAIL: find_middle\n");
    goto cleanup;
  }

  value = 50;
  node = slist_find(&list, &value, int_equal);
  passed = node != NULL && node == list.tail;
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_last\n");
  } else {
    fprintf(stderr, "FAIL: find_last\n");
    goto cleanup;
  }

  value = 99;
  node = slist_find(&list, &value, int_equal);
  passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_not_found\n");
  } else {
    fprintf(stderr, "FAIL: find_not_found\n");
    goto cleanup;
  }

  value = 20;
  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;
  struct slist_node *first_match = slist_node_at(&list, 1);
  if (first_match == NULL) {
    fprintf(stderr, "FAIL: find_setup\n");
    all_passed = false;
    goto cleanup;
  }

  node = slist_find(&list, &value, int_equal);
  passed = node != NULL &&
           node == first_match &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_duplicate\n");
  } else {
    fprintf(stderr, "FAIL: find_duplicate\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool int_greater_than(const void *element, void *context) {
  if (context == NULL) {
    return false;
  }

  int value;
  const int *threshold = context;

  memcpy(&value, element, sizeof(value));

  return value > *threshold;
}

static bool int_is_even(const void *element, void *context) {
  (void)context;

  int value;
  memcpy(&value, element, sizeof(value));

  return value % 2 == 0;
}

static bool test_slist_find_if(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: find_if_setup\n");
    return false;
  }

  int threshold = 15;
  struct slist_node *node = slist_find_if(NULL, int_greater_than, &threshold);
  bool passed = node == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_if_null_list\n");
  } else {
    fprintf(stderr, "FAIL: find_if_null_list\n");
  }

  node = slist_find_if(&list, int_greater_than, &threshold);
  passed = node == NULL && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_if_empty\n");
  } else {
    fprintf(stderr, "FAIL: find_if_empty\n");
  }

  const int values[] = {11, 20, 31, 40};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (slist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: find_if_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  node = slist_find_if(&list, NULL, &threshold);
  passed = node == NULL && slist_int_values_equal(&list, values, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_if_null_predicate\n");
  } else {
    fprintf(stderr, "FAIL: find_if_null_predicate\n");
  }

  threshold = 10;
  node = slist_find_if(&list, int_greater_than, &threshold);
  passed = node == list.head && slist_int_values_equal(&list, values, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_if_first\n");
  } else {
    fprintf(stderr, "FAIL: find_if_first\n");
  }

  threshold = 15;
  node = slist_find_if(&list, int_greater_than, &threshold);
  passed = node == slist_node_at(&list, 1) &&
           slist_int_values_equal(&list, values, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_if_middle\n");
  } else {
    fprintf(stderr, "FAIL: find_if_middle\n");
  }

  threshold = 35;
  node = slist_find_if(&list, int_greater_than, &threshold);
  passed = node == list.tail && slist_int_values_equal(&list, values, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_if_last\n");
  } else {
    fprintf(stderr, "FAIL: find_if_last\n");
  }

  threshold = 40;
  node = slist_find_if(&list, int_greater_than, &threshold);
  passed = node == NULL && slist_int_values_equal(&list, values, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_if_not_found\n");
  } else {
    fprintf(stderr, "FAIL: find_if_not_found\n");
  }

  node = slist_find_if(&list, int_is_even, NULL);
  passed = node == slist_node_at(&list, 1) &&
           slist_int_values_equal(&list, values, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: find_if_null_context\n");
  } else {
    fprintf(stderr, "FAIL: find_if_null_context\n");
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

struct foreach_test_context {
  int values[3];
  size_t count;
  bool overflow;
};

static void record_value(const void *element, void *ctx) {
  struct foreach_test_context *context = ctx;
  const size_t capacity = sizeof(context->values) / sizeof(context->values[0]);
  if (context->count >= capacity) {
    context->overflow = true;
    return;
  }

  int value;
  memcpy(&value, element, sizeof(value));

  context->values[context->count] = value;
  context->count++;
}

static size_t null_ctx_calls;
static bool null_ctx_ok;

static void record_null_context(const void *element, void *ctx) {
  (void)element;

  null_ctx_calls++;
  null_ctx_ok &= ctx == NULL;
}

static bool test_slist_foreach(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: foreach_setup\n");
    return false;
  }

  struct foreach_test_context context = {0};

  int ret = slist_foreach(NULL, record_value, &context);
  bool passed = ret == -1 && context.count == 0 && !context.overflow;
  all_passed &= passed;
  if (passed) {
    printf("PASS: foreach_null_list\n");
  } else {
    fprintf(stderr, "FAIL: foreach_null_list\n");
    goto cleanup;
  }

  ret = slist_foreach(&list, record_value, &context);
  passed = ret == 0 && context.count == 0 && !context.overflow;
  all_passed &= passed;
  if (passed) {
    printf("PASS: foreach_empty\n");
  } else {
    fprintf(stderr, "FAIL: foreach_empty\n");
    goto cleanup;
  }

  ret = slist_foreach(&list, NULL, &context);
  passed = ret == -1 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: foreach_empty_null_visit\n");
  } else {
    fprintf(stderr, "FAIL: foreach_empty_null_visit\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: foreach_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected_single[] = {10};
  struct slist_node *old_head = list.head;
  struct slist_node *old_tail = list.tail;

  ret = slist_foreach(&list, NULL, &context);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected_single, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: foreach_null_visit\n");
  } else {
    fprintf(stderr, "FAIL: foreach_null_visit\n");
    goto cleanup;
  }

  context = (struct foreach_test_context){0};
  ret = slist_foreach(&list, record_value, &context);
  passed = ret == 0 &&
           context.count == 1 &&
           !context.overflow &&
           context.values[0] == 10;
  all_passed &= passed;
  if (passed) {
    printf("PASS: foreach_single\n");
  } else {
    fprintf(stderr, "FAIL: foreach_single\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){20}) != 0 ||
      slist_push_back(&list, &(int){30}) != 0) {
    fprintf(stderr, "FAIL: foreach_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected[] = {10, 20, 30};
  const size_t count = sizeof(expected) / sizeof(expected[0]);

  old_head = list.head;
  old_tail = list.tail;

  context = (struct foreach_test_context){0};
  ret = slist_foreach(&list, record_value, &context);
  passed = ret == 0 &&
           context.count == count &&
           !context.overflow &&
           context.values[0] == expected[0] &&
           context.values[1] == expected[1] &&
           context.values[2] == expected[2] &&
           list.head == old_head &&
           list.tail == old_tail &&
           slist_int_values_equal(&list, expected, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: foreach_multiple\n");
  } else {
    fprintf(stderr, "FAIL: foreach_multiple\n");
    goto cleanup;
  }

  null_ctx_calls = 0;
  null_ctx_ok = true;

  ret = slist_foreach(&list, record_null_context, NULL);
  passed = ret == 0 && null_ctx_calls == count && null_ctx_ok;
  all_passed &= passed;
  if (passed) {
    printf("PASS: foreach_null_ctx\n");
  } else {
    fprintf(stderr, "FAIL: foreach_null_ctx\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

/* List operations */
static bool test_slist_reverse(void) {
  bool all_passed = true;
  struct slist list;
  if (slist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: reverse_setup\n");
    return false;
  }

  int ret = slist_reverse(NULL);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: reverse_null_list\n");
  } else {
    fprintf(stderr, "FAIL: reverse_null_list\n");
    goto cleanup;
  }

  struct slist zero_list = {0};
  ret = slist_reverse(&zero_list);
  passed = ret == -1 && slist_is_in_empty_state(&zero_list, 0);
  all_passed &= passed;
  if (passed) {
    printf("PASS: reverse_zero_element_size\n");
  } else {
    fprintf(stderr, "FAIL: reverse_zero_element_size\n");
    goto cleanup;
  }

  ret = slist_reverse(&list);
  passed = ret == 0 && slist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: reverse_empty\n");
  } else {
    fprintf(stderr, "FAIL: reverse_empty\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: reverse_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected_single[] = {10};
  struct slist_node *old_head = list.head;

  ret = slist_reverse(&list);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_head &&
           slist_int_values_equal(&list, expected_single, 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: reverse_single\n");
  } else {
    fprintf(stderr, "FAIL: reverse_single\n");
    goto cleanup;
  }

  if (slist_push_back(&list, &(int){20}) != 0) {
    fprintf(stderr, "FAIL: reverse_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected_two[] = {20, 10};
  old_head = list.head;
  struct slist_node *old_tail = list.tail;

  ret = slist_reverse(&list);
  passed = ret == 0 &&
           list.head == old_tail &&
           list.tail == old_head &&
           slist_int_values_equal(&list, expected_two, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: reverse_two\n");
  } else {
    fprintf(stderr, "FAIL: reverse_two\n");
    goto cleanup;
  }

  slist_clear(&list);

  const int expected[] = {10, 20, 30};
  const int expected_reversed[] = {30, 20, 10};
  const size_t count = sizeof(expected) / sizeof(expected[0]);

  for (size_t i = 0; i < count; i++) {
    if (slist_push_back(&list, &expected[i]) != 0) {
      fprintf(stderr, "FAIL: reverse_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct slist_node *old_nodes[3];

  for (size_t i = 0; i < count; i++) {
    old_nodes[i] = slist_node_at(&list, i);

    if (old_nodes[i] == NULL) {
      fprintf(stderr, "FAIL: reverse_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  ret = slist_reverse(&list);
  passed = ret == 0 &&
           list.head == old_nodes[count - 1] &&
           list.tail == old_nodes[0] &&
           slist_int_values_equal(&list, expected_reversed, count);

  struct slist_node *current = slist_begin(&list);

  for (size_t i = 0; i < count && passed; i++) {
    passed &= current == old_nodes[count - 1 - i];
    current = slist_next(current);
  }

  all_passed &= passed;
  if (passed) {
    printf("PASS: reverse_multiple\n");
  } else {
    fprintf(stderr, "FAIL: reverse_multiple\n");
    goto cleanup;
  }

  ret = slist_reverse(&list);
  passed = ret == 0 &&
           list.head == old_nodes[0] &&
           list.tail == old_nodes[count - 1] &&
           slist_int_values_equal(&list, expected, count);

  current = slist_begin(&list);

  for (size_t i = 0; i < count && passed; i++) {
    passed &= current == old_nodes[i];
    current = slist_next(current);
  }

  all_passed &= passed;
  if (passed) {
    printf("PASS: reverse_twice\n");
  } else {
    fprintf(stderr, "FAIL: reverse_twice\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_concat(void) {
  bool all_passed = true;
  struct slist dst;
  struct slist src;
  struct slist other = {0};

  if (slist_init(&dst, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    return false;
  }

  if (slist_init(&src, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    slist_destroy(&dst);
    return false;
  }

  if (slist_init(&other, sizeof(int) + 1) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    return false;
  }

  int ret = slist_concat(&dst, &dst);
  bool passed = ret == -1 && slist_is_in_empty_state(&dst, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_self_empty\n");
  } else {
    fprintf(stderr, "FAIL: concat_self_empty\n");
    goto cleanup;
  }

  struct slist zero_dst = {0};
  struct slist zero_src = {0};

  ret = slist_concat(&zero_dst, &zero_src);
  passed = ret == -1 &&
           slist_is_in_empty_state(&zero_dst, 0) &&
           slist_is_in_empty_state(&zero_src, 0);
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_zero_element_size\n");
  } else {
    fprintf(stderr, "FAIL: concat_zero_element_size\n");
    goto cleanup;
  }

  ret = slist_concat(&dst, &other);
  passed = ret == -1 &&
           slist_is_in_empty_state(&dst, sizeof(int)) &&
           slist_is_in_empty_state(&other, sizeof(int) + 1);
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_size_mismatch_empty\n");
  } else {
    fprintf(stderr, "FAIL: concat_size_mismatch_empty\n");
    goto cleanup;
  }

  ret = slist_concat(&dst, &src);
  passed = ret == 0 &&
           slist_is_in_empty_state(&dst, sizeof(int)) &&
           slist_is_in_empty_state(&src, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_both_empty\n");
  } else {
    fprintf(stderr, "FAIL: concat_both_empty\n");
    goto cleanup;
  }

  if (slist_push_back(&src, &(int){30}) != 0 ||
      slist_push_back(&src, &(int){40}) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int expected_src[] = {30, 40};

  struct slist_node *old_src_head = src.head;
  struct slist_node *old_src_tail = src.tail;

  ret = slist_concat(NULL, &src);
  passed = ret == -1 &&
           src.head == old_src_head &&
           src.tail == old_src_tail &&
           slist_int_values_equal(&src, expected_src, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_null_dst\n");
  } else {
    fprintf(stderr, "FAIL: concat_null_dst\n");
    goto cleanup;
  }

  ret = slist_concat(&dst, &src);
  passed = ret == 0 &&
           dst.head == old_src_head &&
           dst.tail == old_src_tail &&
           slist_int_values_equal(&dst, expected_src, 2) &&
           slist_is_in_empty_state(&src, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_empty_dst\n");
  } else {
    fprintf(stderr, "FAIL: concat_empty_dst\n");
    abort();
  }

  struct slist_node *old_dst_head = dst.head;
  struct slist_node *old_dst_tail = dst.tail;

  ret = slist_concat(&dst, NULL);
  passed = ret == -1 &&
           dst.head == old_dst_head &&
           dst.tail == old_dst_tail &&
           slist_int_values_equal(&dst, expected_src, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_null_src\n");
  } else {
    fprintf(stderr, "FAIL: concat_null_src\n");
    goto cleanup;
  }

  ret = slist_concat(&dst, &dst);
  passed = ret == -1 &&
           dst.head == old_dst_head &&
           dst.tail == old_dst_tail &&
           slist_int_values_equal(&dst, expected_src, 2);
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_self_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: concat_self_nonempty\n");
    abort();
  }

  ret = slist_concat(&dst, &src);
  passed = ret == 0 &&
           dst.head == old_dst_head &&
           dst.tail == old_dst_tail &&
           slist_int_values_equal(&dst, expected_src, 2) &&
           slist_is_in_empty_state(&src, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_empty_src\n");
  } else {
    fprintf(stderr, "FAIL: concat_empty_src\n");
    goto cleanup;
  }

  const int expected_concat[] = {30, 40, 50, 60};
  const size_t count = sizeof(expected_concat) / sizeof(expected_concat[0]);

  if (slist_push_back(&src, &(int){50}) != 0 ||
      slist_push_back(&src, &(int){60}) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    all_passed = false;
    goto cleanup;
  }

  old_dst_head = dst.head;
  old_dst_tail = dst.tail;
  old_src_head = src.head;
  old_src_tail = src.tail;

  ret = slist_concat(&dst, &src);
  passed = ret == 0 &&
           dst.head == old_dst_head &&
           dst.tail == old_src_tail &&
           slist_int_values_equal(&dst, expected_concat, count) &&
           slist_next(old_dst_head) == old_dst_tail &&
           slist_next(old_dst_tail) == old_src_head &&
           slist_next(old_src_head) == old_src_tail &&
           slist_is_in_empty_state(&src, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: concat_nonempty\n");
    abort();
  }

  unsigned char data[sizeof(int) + 1];
  memset(data, 0xA5, sizeof data);

  if (slist_push_back(&other, data) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    all_passed = false;
    goto cleanup;
  }

  old_dst_head = dst.head;
  old_dst_tail = dst.tail;
  struct slist_node *old_other_head = other.head;
  struct slist_node *old_other_tail = other.tail;

  ret = slist_concat(&dst, &other);
  unsigned char after[sizeof data];

  passed = ret == -1 &&
           dst.head == old_dst_head &&
           dst.tail == old_dst_tail &&
           other.head == old_other_head &&
           other.tail == old_other_tail &&
           dst.element_size == sizeof(int) &&
           other.element_size == sizeof data &&
           other.size == 1 &&
           slist_int_values_equal(&dst, expected_concat, count) &&
           slist_front(&other, after) == 0 &&
           memcmp(data, after, sizeof data) == 0;
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_size_mismatch\n");
  } else {
    fprintf(stderr, "FAIL: concat_size_mismatch\n");
    goto cleanup;
  }

  const int expected_reuse[] = {99};

  ret = slist_push_back(&src, &(int){99});

  passed = ret == 0 &&
           src.head != NULL &&
           src.head == src.tail &&
           slist_int_values_equal(&src, expected_reuse, 1) &&
           dst.head == old_dst_head &&
           dst.tail == old_src_tail &&
           slist_int_values_equal(&dst, expected_concat, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_src_reuse\n");
  } else {
    fprintf(stderr, "FAIL: concat_src_reuse\n");
    goto cleanup;
  }

  slist_destroy(&src);
  passed = dst.head == old_dst_head &&
           dst.tail == old_src_tail &&
           slist_int_values_equal(&dst, expected_concat, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: concat_src_destroy\n");
  } else {
    fprintf(stderr, "FAIL: concat_src_destroy\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&other);
  slist_destroy(&src);
  slist_destroy(&dst);
  return all_passed;
}

static bool test_slist_char(void) {
  bool all_passed = true;
  struct slist list;

  int ret = slist_init(&list, sizeof(char));
  bool passed = ret == 0 && slist_is_in_empty_state(&list, sizeof(char));
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_init\n");
  } else {
    fprintf(stderr, "FAIL: char_init\n");
    return false;
  }

  char a = 'A';
  char b = 'B';
  char c = 'C';
  char out;

  ret = slist_push_back(&list, &a);
  passed = ret == 0 && slist_get(&list, 0, &out) == 0 && out == a;
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_push_back_A\n");
  } else {
    fprintf(stderr, "FAIL: char_push_back_A\n");
    goto cleanup;
  }

  ret = slist_push_back(&list, &b);
  passed = ret == 0 && slist_get(&list, 1, &out) == 0 && out == b;
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_push_back_B\n");
  } else {
    fprintf(stderr, "FAIL: char_push_back_B\n");
    goto cleanup;
  }

  ret = slist_push_front(&list, &c);
  passed = ret == 0 && slist_get(&list, 0, &out) == 0 && out == c;
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_push_front_C\n");
  } else {
    fprintf(stderr, "FAIL: char_push_front_C\n");
    goto cleanup;
  }

  ret = slist_get(&list, 1, &out);
  passed = ret == 0 && out == a;
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_get\n");
  } else {
    fprintf(stderr, "FAIL: char_get\n");
    goto cleanup;
  }

  ret = slist_pop_front(&list, &out);
  passed = ret == 0 && out == c;
  all_passed &= passed;
  if (passed) {
    printf("PASS: char_pop_front\n");
  } else {
    fprintf(stderr, "FAIL: char_pop_front\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_double(void) {
  bool all_passed = true;
  struct slist list;

  int ret = slist_init(&list, sizeof(double));
  bool passed = ret == 0 && slist_is_in_empty_state(&list, sizeof(double));
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_init\n");
  } else {
    fprintf(stderr, "FAIL: double_init\n");
    return false;
  }

  const double values[] = {1.25, 2.5, 3.75};
  const double replacement = 9.5;
  double out;

  double value = values[0];
  ret = slist_push_back(&list, &value);
  passed = ret == 0 && slist_get(&list, 0, &out) == 0 && out == value;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_push_back_1.25\n");
  } else {
    fprintf(stderr, "FAIL: double_push_back_1.25\n");
    goto cleanup;
  }

  value = values[1];
  ret = slist_push_back(&list, &value);
  passed = ret == 0 && slist_get(&list, 1, &out) == 0 && out == value;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_push_back_2.5\n");
  } else {
    fprintf(stderr, "FAIL: double_push_back_2.5\n");
    goto cleanup;
  }

  value = values[2];
  ret = slist_push_back(&list, &value);
  passed = ret == 0 && slist_get(&list, 2, &out) == 0 && out == value;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_push_back_3.75\n");
  } else {
    fprintf(stderr, "FAIL: double_push_back_3.75\n");
    goto cleanup;
  }

  ret = slist_set(&list, 1, &replacement);
  passed = ret == 0 && slist_get(&list, 1, &out) == 0 && out == replacement;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_set\n");
  } else {
    fprintf(stderr, "FAIL: double_set\n");
    goto cleanup;
  }

  ret = slist_get(&list, 1, &out);
  passed = ret == 0 && out == replacement;
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_get\n");
  } else {
    fprintf(stderr, "FAIL: double_get\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

struct test_record {
  int id;
  double score;
  char name[16];
};

static bool test_record_equal(const struct test_record *a,
                              const struct test_record *b) {
  return a->id == b->id &&
         a->score == b->score &&
         memcmp(a->name, b->name, sizeof(a->name)) == 0;
}

static bool test_slist_struct(void) {
  bool all_passed = true;
  struct slist list;

  int ret = slist_init(&list, sizeof(struct test_record));
  bool passed =
      ret == 0 && slist_is_in_empty_state(&list, sizeof(struct test_record));
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_init\n");
  } else {
    fprintf(stderr, "FAIL: struct_init\n");
    return false;
  }

  const struct test_record values[] = {
      {.id = 1, .score = 85.5, .name = "Alice"},
      {.id = 2, .score = 90.0, .name = "Bob"},
      {.id = 3, .score = 72.5, .name = "Charlie"},
  };

  struct test_record out;
  ret = slist_push_back(&list, &values[0]);
  passed = ret == 0 &&
           slist_get(&list, 0, &out) == 0 &&
           test_record_equal(&out, &values[0]);
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_push_0\n");
  } else {
    fprintf(stderr, "FAIL: struct_push_0\n");
    goto cleanup;
  }

  ret = slist_push_back(&list, &values[2]);
  passed = ret == 0 &&
           slist_get(&list, 1, &out) == 0 &&
           test_record_equal(&out, &values[2]);
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_push_2\n");
  } else {
    fprintf(stderr, "FAIL: struct_push_2\n");
    goto cleanup;
  }

  ret = slist_insert(&list, 1, &values[1]);
  passed = ret == 0 &&
           slist_get(&list, 1, &out) == 0 &&
           test_record_equal(&out, &values[1]);
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_insert\n");
  } else {
    fprintf(stderr, "FAIL: struct_insert\n");
    goto cleanup;
  }

  out = values[0];
  ret = slist_get(&list, 1, &out);
  passed = ret == 0 && test_record_equal(&out, &values[1]);
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_get\n");
  } else {
    fprintf(stderr, "FAIL: struct_get\n");
    goto cleanup;
  }

  out = values[0];
  ret = slist_erase(&list, 1, &out);
  passed = ret == 0 && test_record_equal(&out, &values[1]);
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_erase\n");
  } else {
    fprintf(stderr, "FAIL: struct_erase\n");
    goto cleanup;
  }

  ret = slist_get(&list, 1, &out);
  passed = ret == 0 && test_record_equal(&out, &values[2]);
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_get_after_erase\n");
  } else {
    fprintf(stderr, "FAIL: struct_get_after_erase\n");
    goto cleanup;
  }

cleanup:
  slist_destroy(&list);
  return all_passed;
}

static bool test_slist_pointer(void) {
  bool all_passed = true;
  struct slist list;

  int ret = slist_init(&list, sizeof(int *));
  bool passed = ret == 0 && slist_is_in_empty_state(&list, sizeof(int *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_init\n");
  } else {
    fprintf(stderr, "FAIL: pointer_init\n");
    return false;
  }

  int value = 42;
  int *ptr = &value;
  int *null_ptr = NULL;
  int *out = NULL;

  ret = slist_push_back(&list, &ptr);
  passed = ret == 0;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_push\n");
  } else {
    fprintf(stderr, "FAIL: pointer_push\n");
    goto cleanup;
  }

  ret = slist_push_back(&list, &null_ptr);
  passed = ret == 0;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_push_null\n");
  } else {
    fprintf(stderr, "FAIL: pointer_push_null\n");
    goto cleanup;
  }

  ret = slist_get(&list, 0, &out);
  passed = ret == 0 && out == ptr;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_get\n");
  } else {
    fprintf(stderr, "FAIL: pointer_get\n");
    goto cleanup;
  }

  ret = slist_pop_back(&list, &out);
  passed = ret == 0 && out == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_pop_null\n");
  } else {
    fprintf(stderr, "FAIL: pointer_pop_null\n");
    goto cleanup;
  }

  ret = slist_pop_front(&list, &out);
  passed =
      ret == 0 && out == ptr && slist_is_in_empty_state(&list, sizeof(int *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_pop_last\n");
  } else {
    fprintf(stderr, "FAIL: pointer_pop_last\n");
    goto cleanup;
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
  passed &= test_slist_pop_back();
  passed &= test_slist_insert();
  passed &= test_slist_erase();
  passed &= test_slist_insert_after();
  passed &= test_slist_erase_after();
  passed &= test_slist_clear();

  passed &= test_slist_front();
  passed &= test_slist_back();
  passed &= test_slist_get();
  passed &= test_slist_set();

  passed &= test_slist_begin();
  passed &= test_slist_end();
  passed &= test_slist_next();
  passed &= test_slist_node_at();
  passed &= test_slist_node_get();
  passed &= test_slist_node_set();

  passed &= test_slist_find();
  passed &= test_slist_find_if();
  passed &= test_slist_foreach();

  passed &= test_slist_reverse();
  passed &= test_slist_concat();

  passed &= test_slist_char();
  passed &= test_slist_double();
  passed &= test_slist_struct();
  passed &= test_slist_pointer();

  if (!passed) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
