#include "dlist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Internal helpers */
static bool dlist_is_in_empty_state(const struct dlist *list,
                                    size_t expected_element_size) {
  return list != NULL &&
         list->head == NULL &&
         list->tail == NULL &&
         list->size == 0 &&
         list->element_size == expected_element_size;
}

static bool dlist_is_in_singleton_state(const struct dlist *list,
                                        size_t expected_element_size) {
  return list != NULL &&
         list->head != NULL &&
         list->head == list->tail &&
         list->size == 1 &&
         list->element_size == expected_element_size;
}

static bool dlist_int_values_equal(const struct dlist *list,
                                   const int *expected, size_t count) {
  if (list == NULL ||
      expected == NULL ||
      list->size != count ||
      list->element_size != sizeof(int)) {
    return false;
  }

  for (size_t i = 0; i < count; i++) {
    int out;

    if (dlist_get(list, i, &out) != 0 || out != expected[i]) {
      return false;
    }
  }

  return true;
}

/* Lifecycle */
static bool test_dlist_init(void) {
  bool all_passed = true;
  struct dlist list;

  int ret = dlist_init(&list, sizeof(int));
  bool passed = ret == 0 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_success\n");
  } else {
    fprintf(stderr, "FAIL: init_success\n");
  }

  ret = dlist_init(NULL, sizeof(int));
  passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_null_list\n");
  } else {
    fprintf(stderr, "FAIL: init_null_list\n");
  }

  struct dlist unchanged = {
      .element_size = sizeof(int),
  };

  ret = dlist_init(&unchanged, 0);
  passed = ret == -1 && dlist_is_in_empty_state(&unchanged, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_zero_element_size\n");
  } else {
    fprintf(stderr, "FAIL: init_zero_element_size\n");
  }

  ret = dlist_init(&unchanged, SIZE_MAX);
  passed = ret == -1 && dlist_is_in_empty_state(&unchanged, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: init_element_size_overflow\n");
  } else {
    fprintf(stderr, "FAIL: init_element_size_overflow\n");
  }

  return all_passed;
}

static bool test_dlist_destroy(void) {
  bool all_passed = true;

  dlist_destroy(NULL);
  printf("PASS: destroy_null\n");

  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: destroy_setup\n");
    return false;
  }

  struct dlist zero = {0};

  dlist_destroy(&zero);
  bool passed = dlist_is_in_empty_state(&zero, 0);
  all_passed &= passed;
  if (passed) {
    printf("PASS: destroy_zero_initialized\n");
  } else {
    fprintf(stderr, "FAIL: destroy_zero_initialized\n");
    goto cleanup;
  }

  int first = 10;
  int second = 20;

  if (dlist_push_back(&list, &first) != 0 ||
      dlist_push_back(&list, &second) != 0) {
    fprintf(stderr, "FAIL: destroy_nonempty_setup\n");
    all_passed = false;
    goto cleanup;
  }

  dlist_destroy(&list);
  passed = dlist_is_in_empty_state(&list, 0);
  all_passed &= passed;
  if (passed) {
    printf("PASS: destroy_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: destroy_nonempty\n");
    goto cleanup;
  }

  dlist_destroy(&list);
  passed = dlist_is_in_empty_state(&list, 0);
  all_passed &= passed;
  if (passed) {
    printf("PASS: destroy_repeated\n");
  } else {
    fprintf(stderr, "FAIL: destroy_repeated\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_size(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: size_setup\n");
    return false;
  }

  size_t ret = dlist_size(NULL);
  bool passed = ret == 0;
  all_passed &= passed;
  if (passed) {
    printf("PASS: size_null\n");
  } else {
    fprintf(stderr, "FAIL: size_null\n");
  }

  ret = dlist_size(&list);
  passed = ret == 0;
  all_passed &= passed;
  if (passed) {
    printf("PASS: size_empty\n");
  } else {
    fprintf(stderr, "FAIL: size_empty\n");
  }

  return all_passed;
}

static bool test_dlist_is_empty(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: is_empty_setup\n");
    return false;
  }

  bool passed = dlist_is_empty(NULL);
  all_passed &= passed;
  if (passed) {
    printf("PASS: is_empty_null\n");
  } else {
    fprintf(stderr, "FAIL: is_empty_null\n");
  }

  passed = dlist_is_empty(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: is_empty_empty\n");
  } else {
    fprintf(stderr, "FAIL: is_empty_empty\n");
  }

  return all_passed;
}

static bool test_dlist_push_front(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_front_setup\n");
    return false;
  }

  int value = 10;

  int ret = dlist_push_front(NULL, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_null_list\n");
  } else {
    fprintf(stderr, "FAIL: push_front_null_list\n");
    goto cleanup;
  }

  ret = dlist_push_front(&list, NULL);
  passed = ret == -1 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_null_value\n");
  } else {
    fprintf(stderr, "FAIL: push_front_null_value\n");
    goto cleanup;
  }

  struct dlist zero = {0};

  ret = dlist_push_front(&zero, &value);
  passed = ret == -1 && dlist_is_in_empty_state(&zero, 0);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_zero_initialized\n");
  } else {
    fprintf(stderr, "FAIL: push_front_zero_initialized\n");
    goto cleanup;
  }

  int first = 10;

  ret = dlist_push_front(&list, &first);
  passed = ret == 0 &&
           dlist_is_in_singleton_state(&list, sizeof(int)) &&
           dlist_size(&list) == 1 &&
           !dlist_is_empty(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_empty\n");
  } else {
    fprintf(stderr, "FAIL: push_front_empty\n");
    goto cleanup;
  }

  struct dlist_node *old_head = list.head;
  int second = 20;

  ret = dlist_push_front(&list, &second);
  passed = ret == 0 &&
           list.head != NULL &&
           list.head != old_head &&
           list.tail == old_head &&
           list.size == 2 &&
           list.element_size == sizeof(int);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_front_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: push_front_nonempty\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_push_back(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: push_back_setup\n");
    return false;
  }

  int value = 10;

  int ret = dlist_push_back(NULL, &value);
  bool passed = ret == -1;
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_null_list\n");
  } else {
    fprintf(stderr, "FAIL: push_back_null_list\n");
    goto cleanup;
  }

  ret = dlist_push_back(&list, NULL);
  passed = ret == -1 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_null_value\n");
  } else {
    fprintf(stderr, "FAIL: push_back_null_value\n");
    goto cleanup;
  }

  struct dlist zero = {0};

  ret = dlist_push_back(&zero, &value);
  passed = ret == -1 && dlist_is_in_empty_state(&zero, 0);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_zero_initialized\n");
  } else {
    fprintf(stderr, "FAIL: push_back_zero_initialized\n");
    goto cleanup;
  }

  int first = 10;

  ret = dlist_push_back(&list, &first);
  passed = ret == 0 &&
           dlist_is_in_singleton_state(&list, sizeof(int)) &&
           dlist_size(&list) == 1 &&
           !dlist_is_empty(&list);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_empty\n");
  } else {
    fprintf(stderr, "FAIL: push_back_empty\n");
    goto cleanup;
  }

  struct dlist_node *old_tail = list.tail;
  int second = 20;

  ret = dlist_push_back(&list, &second);
  passed = ret == 0 &&
           list.tail != NULL &&
           list.tail != old_tail &&
           list.head == old_tail &&
           list.size == 2 &&
           list.element_size == sizeof(int);
  all_passed &= passed;
  if (passed) {
    printf("PASS: push_back_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: push_back_nonempty\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_pop_front(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_front_setup\n");
    return false;
  }

  int out = -999;

  int ret = dlist_pop_front(NULL, &out);
  bool passed = ret == -1 && out == -999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_null_list\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_null_list\n");
    goto cleanup;
  }

  ret = dlist_pop_front(&list, &out);
  passed =
      ret == -1 && out == -999 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_empty\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_empty\n");
    goto cleanup;
  }

  int first = 10;
  int second = 20;

  if (dlist_push_back(&list, &first) != 0 ||
      dlist_push_back(&list, &second) != 0) {
    fprintf(stderr, "FAIL: pop_front_nonempty_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct dlist_node *old_tail = list.tail;

  ret = dlist_pop_front(&list, &out);
  passed = ret == 0 &&
           out == 10 &&
           dlist_is_in_singleton_state(&list, sizeof(int)) &&
           list.head == old_tail;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_nonempty\n");
    goto cleanup;
  }

  out = -999;

  ret = dlist_pop_front(&list, &out);
  passed = ret == 0 && out == 20 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_singleton\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_singleton\n");
    goto cleanup;
  }

  if (dlist_push_back(&list, &first) != 0) {
    fprintf(stderr, "FAIL: pop_front_null_out_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ret = dlist_pop_front(&list, NULL);
  passed = ret == 0 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_front_null_out\n");
  } else {
    fprintf(stderr, "FAIL: pop_front_null_out\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_pop_back(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: pop_back_setup\n");
    return false;
  }

  int out = -999;

  int ret = dlist_pop_back(NULL, &out);
  bool passed = ret == -1 && out == -999;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_null_list\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_null_list\n");
    goto cleanup;
  }

  ret = dlist_pop_back(&list, &out);
  passed =
      ret == -1 && out == -999 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_empty\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_empty\n");
    goto cleanup;
  }

  int first = 10;
  int second = 20;

  if (dlist_push_back(&list, &first) != 0 ||
      dlist_push_back(&list, &second) != 0) {
    fprintf(stderr, "FAIL: pop_back_nonempty_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct dlist_node *old_head = list.head;

  ret = dlist_pop_back(&list, &out);
  passed = ret == 0 &&
           out == 20 &&
           dlist_is_in_singleton_state(&list, sizeof(int)) &&
           list.tail == old_head;
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_nonempty\n");
    goto cleanup;
  }

  out = -999;

  ret = dlist_pop_back(&list, &out);
  passed = ret == 0 && out == 10 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_singleton\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_singleton\n");
    goto cleanup;
  }

  if (dlist_push_back(&list, &first) != 0) {
    fprintf(stderr, "FAIL: pop_back_null_out_setup\n");
    all_passed = false;
    goto cleanup;
  }

  ret = dlist_pop_back(&list, NULL);
  passed = ret == 0 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pop_back_null_out\n");
  } else {
    fprintf(stderr, "FAIL: pop_back_null_out\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_insert(void) {
  bool all_passed = true;
  struct dlist list = {0};

  int value = 0;

  int ret = dlist_insert(NULL, 0, &value);
  bool passed = ret == -1;
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_null_list\n");
  } else {
    fprintf(stderr, "FAIL: insert_null_list\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: insert_setup\n");
    return false;
  }

  struct dlist zero = {0};

  ret = dlist_insert(&zero, 0, &value);
  passed = ret == -1 && dlist_is_in_empty_state(&zero, 0);
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_zero_initialized\n");
  } else {
    fprintf(stderr, "FAIL: insert_zero_initialized\n");
    goto cleanup;
  }

  value = 20;

  const int expected_empty[] = {20};
  const size_t count_empty = sizeof(expected_empty) / sizeof(expected_empty[0]);

  ret = dlist_insert(&list, 0, &value);
  passed = ret == 0 &&
           dlist_is_in_singleton_state(&list, sizeof(int)) &&
           dlist_int_values_equal(&list, expected_empty, count_empty);
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_empty\n");
  } else {
    fprintf(stderr, "FAIL: insert_empty\n");
    goto cleanup;
  }

  value = 10;

  const int expected_front[] = {10, 20};
  const size_t count_front = sizeof(expected_front) / sizeof(expected_front[0]);

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;

  ret = dlist_insert(&list, 0, &value);
  passed = ret == 0 &&
           list.head != old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, expected_front, count_front);
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_front\n");
  } else {
    fprintf(stderr, "FAIL: insert_front\n");
    goto cleanup;
  }

  value = 40;

  const int expected_back[] = {10, 20, 40};
  const size_t count_back = sizeof(expected_back) / sizeof(expected_back[0]);

  old_head = list.head;
  old_tail = list.tail;

  ret = dlist_insert(&list, list.size, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail != old_tail &&
           dlist_int_values_equal(&list, expected_back, count_back);
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_back\n");
  } else {
    fprintf(stderr, "FAIL: insert_back\n");
    goto cleanup;
  }

  value = 30;

  const int expected_middle[] = {10, 20, 30, 40};
  const size_t count_middle =
      sizeof(expected_middle) / sizeof(expected_middle[0]);

  old_head = list.head;
  old_tail = list.tail;

  ret = dlist_insert(&list, 2, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, expected_middle, count_middle);
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_middle\n");
  } else {
    fprintf(stderr, "FAIL: insert_middle\n");
    goto cleanup;
  }

  old_head = list.head;
  old_tail = list.tail;

  ret = dlist_insert(&list, 0, NULL);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, expected_middle, count_middle);
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_null_value\n");
  } else {
    fprintf(stderr, "FAIL: insert_null_value\n");
    goto cleanup;
  }

  ret = dlist_insert(&list, list.size + 1, &value);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, expected_middle, count_middle);
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: insert_out_of_range\n");
    goto cleanup;
  }

  ret = dlist_insert(&list, SIZE_MAX, &value);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, expected_middle, count_middle);
  all_passed &= passed;

  if (passed) {
    printf("PASS: insert_max_index\n");
  } else {
    fprintf(stderr, "FAIL: insert_max_index\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_erase(void) {
  bool all_passed = true;
  struct dlist list = {0};

  int out = -999;

  int ret = dlist_erase(NULL, 0, &out);
  bool passed = ret == -1 && out == -999;
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_null_list\n");
  } else {
    fprintf(stderr, "FAIL: erase_null_list\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: erase_setup\n");
    return false;
  }

  ret = dlist_erase(&list, 0, &out);
  passed =
      ret == -1 && out == -999 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_empty\n");
  } else {
    fprintf(stderr, "FAIL: erase_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30, 40, 50};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: erase_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;

  ret = dlist_erase(&list, list.size, &out);
  passed = ret == -1 &&
           out == -999 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: erase_out_of_range\n");
    goto cleanup;
  }

  ret = dlist_erase(&list, SIZE_MAX, &out);
  passed = ret == -1 &&
           out == -999 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_max_index\n");
  } else {
    fprintf(stderr, "FAIL: erase_max_index\n");
    goto cleanup;
  }

  const int expected_middle[] = {10, 20, 40, 50};
  const size_t count_middle =
      sizeof(expected_middle) / sizeof(expected_middle[0]);
  int expected = 30;

  old_head = list.head;
  old_tail = list.tail;

  ret = dlist_erase(&list, 2, &out);
  passed = ret == 0 &&
           out == expected &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, expected_middle, count_middle);
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_middle\n");
  } else {
    fprintf(stderr, "FAIL: erase_middle\n");
    goto cleanup;
  }

  const int expected_front[] = {20, 40, 50};
  const size_t count_front = sizeof(expected_front) / sizeof(expected_front[0]);
  expected = 10;

  old_tail = list.tail;

  ret = dlist_erase(&list, 0, &out);
  passed = ret == 0 &&
           out == expected &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, expected_front, count_front);
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_front\n");
  } else {
    fprintf(stderr, "FAIL: erase_front\n");
    goto cleanup;
  }

  const int expected_back[] = {20, 40};
  const size_t count_back = sizeof(expected_back) / sizeof(expected_back[0]);
  expected = 50;

  old_head = list.head;

  ret = dlist_erase(&list, list.size - 1, &out);
  passed = ret == 0 &&
           out == expected &&
           list.head == old_head &&
           dlist_int_values_equal(&list, expected_back, count_back);
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_back\n");
  } else {
    fprintf(stderr, "FAIL: erase_back\n");
    goto cleanup;
  }

  const int expected_null_out[] = {40};
  const size_t count_null_out =
      sizeof(expected_null_out) / sizeof(expected_null_out[0]);

  old_tail = list.tail;

  ret = dlist_erase(&list, 0, NULL);
  passed = ret == 0 &&
           list.tail == old_tail &&
           dlist_is_in_singleton_state(&list, sizeof(int)) &&
           dlist_int_values_equal(&list, expected_null_out, count_null_out);
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_null_out\n");
  } else {
    fprintf(stderr, "FAIL: erase_null_out\n");
    goto cleanup;
  }

  expected = 40;

  ret = dlist_erase(&list, 0, &out);
  passed = ret == 0 &&
           out == expected &&
           dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;

  if (passed) {
    printf("PASS: erase_singleton\n");
  } else {
    fprintf(stderr, "FAIL: erase_singleton\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_insert_before(void) {
  bool success = false;
  struct dlist list = {0};

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: insert_before_setup\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: insert_before_setup\n");
      goto cleanup;
    }
  }

  struct dlist_node *first = dlist_begin(&list);
  struct dlist_node *second = dlist_next(first);
  struct dlist_node *third = dlist_next(second);

  int ret = dlist_insert_before(NULL, first, &(int){5});
  success = ret == -1 &&
            list.head == first &&
            list.tail == third &&
            dlist_int_values_equal(&list, values, count);
  if (!success) {
    fprintf(stderr, "FAIL: insert_before_null_list\n");
    goto cleanup;
  }

  ret = dlist_insert_before(&list, NULL, &(int){5});
  success = ret == -1 &&
            list.head == first &&
            list.tail == third &&
            dlist_int_values_equal(&list, values, count);
  if (!success) {
    fprintf(stderr, "FAIL: insert_before_null_node\n");
    goto cleanup;
  }

  ret = dlist_insert_before(&list, first, NULL);
  success = ret == -1 &&
            dlist_int_values_equal(&list, values, count) &&
            list.head == first &&
            list.tail == third;
  if (!success) {
    fprintf(stderr, "FAIL: insert_before_null_value\n");
    goto cleanup;
  }

  const int expected_head[] = {5, 10, 20, 30};
  const size_t expected_head_count =
      sizeof(expected_head) / sizeof(expected_head[0]);

  ret = dlist_insert_before(&list, first, &(int){5});
  success = ret == 0 &&
            dlist_int_values_equal(&list, expected_head, expected_head_count) &&
            list.head != first &&
            list.tail == third &&
            dlist_next(list.head) == first &&
            dlist_prev(first) == list.head &&
            dlist_prev(list.head) == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: insert_before_head\n");
    goto cleanup;
  }

  const int expected_middle[] = {5, 10, 15, 20, 30};
  const size_t expected_middle_count =
      sizeof(expected_middle) / sizeof(expected_middle[0]);

  struct dlist_node *old_head = list.head;

  ret = dlist_insert_before(&list, second, &(int){15});

  struct dlist_node *inserted = dlist_next(first);

  success =
      ret == 0 &&
      dlist_int_values_equal(&list, expected_middle, expected_middle_count) &&
      list.head == old_head &&
      list.tail == third &&
      inserted != NULL &&
      inserted != second &&
      dlist_prev(second) == inserted &&
      dlist_next(inserted) == second &&
      dlist_prev(inserted) == first;
  if (!success) {
    fprintf(stderr, "FAIL: insert_before_middle\n");
    goto cleanup;
  }

  printf("PASS: insert_before\n");

  success = true;

cleanup:
  dlist_destroy(&list);
  return success;
}

static bool test_dlist_insert_after(void) {
  bool success = false;
  struct dlist list = {0};

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: insert_after_setup\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: insert_after_setup\n");
      goto cleanup;
    }
  }

  struct dlist_node *first = dlist_begin(&list);
  struct dlist_node *second = dlist_next(first);
  struct dlist_node *third = dlist_next(second);

  int ret = dlist_insert_after(NULL, first, &(int){5});
  success = ret == -1 &&
            list.head == first &&
            list.tail == third &&
            dlist_int_values_equal(&list, values, count);
  if (!success) {
    fprintf(stderr, "FAIL: insert_after_null_list\n");
    goto cleanup;
  }

  ret = dlist_insert_after(&list, NULL, &(int){5});
  success = ret == -1 &&
            list.head == first &&
            list.tail == third &&
            dlist_int_values_equal(&list, values, count);
  if (!success) {
    fprintf(stderr, "FAIL: insert_after_null_node\n");
    goto cleanup;
  }

  ret = dlist_insert_after(&list, first, NULL);
  success = ret == -1 &&
            dlist_int_values_equal(&list, values, count) &&
            list.head == first &&
            list.tail == third;
  if (!success) {
    fprintf(stderr, "FAIL: insert_after_null_value\n");
    goto cleanup;
  }

  const int expected_tail[] = {10, 20, 30, 35};
  const size_t expected_tail_count =
      sizeof(expected_tail) / sizeof(expected_tail[0]);

  ret = dlist_insert_after(&list, third, &(int){35});
  success = ret == 0 &&
            dlist_int_values_equal(&list, expected_tail, expected_tail_count) &&
            list.head == first &&
            list.tail != third &&
            dlist_prev(list.tail) == third &&
            dlist_next(third) == list.tail &&
            dlist_next(list.tail) == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: insert_after_tail\n");
    goto cleanup;
  }

  const int expected_middle[] = {10, 20, 25, 30, 35};
  const size_t expected_middle_count =
      sizeof(expected_middle) / sizeof(expected_middle[0]);

  struct dlist_node *old_tail = list.tail;

  ret = dlist_insert_after(&list, second, &(int){25});

  struct dlist_node *inserted = dlist_prev(third);

  success =
      ret == 0 &&
      dlist_int_values_equal(&list, expected_middle, expected_middle_count) &&
      list.head == first &&
      list.tail == old_tail &&
      inserted != NULL &&
      inserted != second &&
      dlist_next(second) == inserted &&
      dlist_next(inserted) == third &&
      dlist_prev(inserted) == second;
  if (!success) {
    fprintf(stderr, "FAIL: insert_after_middle\n");
    goto cleanup;
  }

  printf("PASS: insert_after\n");

  success = true;

cleanup:
  dlist_destroy(&list);
  return success;
}

static bool test_dlist_erase_node(void) {
  bool success = false;
  struct dlist list = {0};

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: erase_node_setup\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30, 40};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: erase_node_setup\n");
      goto cleanup;
    }
  }

  struct dlist_node *first = dlist_begin(&list);
  struct dlist_node *second = dlist_next(first);
  struct dlist_node *third = dlist_next(second);
  struct dlist_node *fourth = dlist_next(third);

  int out = -999;

  int ret = dlist_erase_node(NULL, list.head, &out);
  success =
      ret == -1 && out == -999 && dlist_int_values_equal(&list, values, count);
  if (!success) {
    fprintf(stderr, "FAIL: erase_node_null_list\n");
    goto cleanup;
  }

  ret = dlist_erase_node(&list, NULL, &out);
  success =
      ret == -1 && out == -999 && dlist_int_values_equal(&list, values, count);
  if (!success) {
    fprintf(stderr, "FAIL: erase_node_null_node\n");
    goto cleanup;
  }

  const int expected_middle[] = {10, 30, 40};
  const size_t expected_middle_count =
      sizeof(expected_middle) / sizeof(expected_middle[0]);

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;

  ret = dlist_erase_node(&list, second, &out);
  success =
      ret == 0 &&
      out == 20 &&
      dlist_int_values_equal(&list, expected_middle, expected_middle_count) &&
      list.head == old_head &&
      list.tail == old_tail &&
      dlist_next(first) == third &&
      dlist_prev(third) == first;
  if (!success) {
    fprintf(stderr, "FAIL: erase_node_middle\n");
    goto cleanup;
  }

  const int expected_head[] = {30, 40};
  const size_t expected_head_count =
      sizeof(expected_head) / sizeof(expected_head[0]);

  ret = dlist_erase_node(&list, first, &out);
  success = ret == 0 &&
            out == 10 &&
            dlist_int_values_equal(&list, expected_head, expected_head_count) &&
            list.head == third &&
            list.tail == fourth &&
            dlist_prev(third) == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: erase_node_head\n");
    goto cleanup;
  }

  const int expected_tail[] = {30};
  const size_t expected_tail_count =
      sizeof(expected_tail) / sizeof(expected_tail[0]);

  ret = dlist_erase_node(&list, fourth, NULL);
  success = ret == 0 &&
            dlist_int_values_equal(&list, expected_tail, expected_tail_count) &&
            list.head == third &&
            list.tail == third &&
            dlist_next(third) == NULL &&
            dlist_prev(third) == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: erase_node_tail\n");
    goto cleanup;
  }

  ret = dlist_erase_node(&list, third, &out);
  success =
      ret == 0 && out == 30 && dlist_is_in_empty_state(&list, sizeof(int));
  if (!success) {
    fprintf(stderr, "FAIL: erase_node_singleton\n");
    goto cleanup;
  }

  printf("PASS: erase_node\n");

  success = true;

cleanup:
  dlist_destroy(&list);
  return success;
}

static bool test_dlist_clear(void) {
  bool all_passed = true;

  dlist_clear(NULL);
  printf("PASS: clear_null\n");

  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: clear_setup\n");
    return false;
  }

  dlist_clear(&list);
  bool passed = dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_empty\n");
  } else {
    fprintf(stderr, "FAIL: clear_empty\n");
    goto cleanup;
  }

  int first = 10;
  int second = 20;

  if (dlist_push_back(&list, &first) != 0 ||
      dlist_push_back(&list, &second) != 0) {
    fprintf(stderr, "FAIL: clear_nonempty_setup\n");
    all_passed = false;
    goto cleanup;
  }

  dlist_clear(&list);
  passed = dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: clear_nonempty\n");
    goto cleanup;
  }

  int value = 42;
  int out = -999;

  if (dlist_push_back(&list, &value) != 0) {
    fprintf(stderr, "FAIL: clear_reuse_setup\n");
    all_passed = false;
    goto cleanup;
  }

  int ret = dlist_pop_front(&list, &out);
  passed = ret == 0 && out == 42 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: clear_reuse\n");
  } else {
    fprintf(stderr, "FAIL: clear_reuse\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_front(void) {
  bool all_passed = true;
  struct dlist list = {0};

  int out = -999;

  int ret = dlist_front(NULL, &out);
  bool passed = ret == -1 && out == -999;
  all_passed &= passed;

  if (passed) {
    printf("PASS: front_null_list\n");
  } else {
    fprintf(stderr, "FAIL: front_null_list\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: front_setup\n");
    return false;
  }

  ret = dlist_front(&list, &out);
  passed = ret == -1 && out == -999;
  all_passed &= passed;

  if (passed) {
    printf("PASS: front_empty\n");
  } else {
    fprintf(stderr, "FAIL: front_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: front_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;
  size_t old_size = list.size;

  ret = dlist_front(&list, NULL);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size;
  all_passed &= passed;

  if (passed) {
    printf("PASS: front_null_out\n");
  } else {
    fprintf(stderr, "FAIL: front_null_out\n");
    goto cleanup;
  }

  ret = dlist_front(&list, &out);
  passed = ret == 0 &&
           out == 10 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size;
  all_passed &= passed;

  if (passed) {
    printf("PASS: front_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: front_nonempty\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_back(void) {
  bool all_passed = true;
  struct dlist list = {0};

  int out = -999;

  int ret = dlist_back(NULL, &out);
  bool passed = ret == -1 && out == -999;
  all_passed &= passed;

  if (passed) {
    printf("PASS: back_null_list\n");
  } else {
    fprintf(stderr, "FAIL: back_null_list\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: back_setup\n");
    return false;
  }

  ret = dlist_back(&list, &out);
  passed = ret == -1 && out == -999;
  all_passed &= passed;

  if (passed) {
    printf("PASS: back_empty\n");
  } else {
    fprintf(stderr, "FAIL: back_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: back_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;
  size_t old_size = list.size;

  ret = dlist_back(&list, NULL);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size;
  all_passed &= passed;

  if (passed) {
    printf("PASS: back_null_out\n");
  } else {
    fprintf(stderr, "FAIL: back_null_out\n");
    goto cleanup;
  }

  ret = dlist_back(&list, &out);
  passed = ret == 0 &&
           out == 30 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size;
  all_passed &= passed;

  if (passed) {
    printf("PASS: back_nonempty\n");
  } else {
    fprintf(stderr, "FAIL: back_nonempty\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_get(void) {
  bool all_passed = true;
  struct dlist list = {0};

  int out = -999;

  int ret = dlist_get(NULL, 0, &out);
  bool passed = ret == -1 && out == -999;
  all_passed &= passed;

  if (passed) {
    printf("PASS: get_null_list\n");
  } else {
    fprintf(stderr, "FAIL: get_null_list\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: get_setup\n");
    return false;
  }

  ret = dlist_get(&list, 0, &out);
  passed = ret == -1 && out == -999;
  all_passed &= passed;

  if (passed) {
    printf("PASS: get_empty\n");
  } else {
    fprintf(stderr, "FAIL: get_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30, 40, 50, 60};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: get_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;
  size_t old_size = list.size;

  ret = dlist_get(&list, 0, NULL);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size;
  all_passed &= passed;

  if (passed) {
    printf("PASS: get_null_out\n");
  } else {
    fprintf(stderr, "FAIL: get_null_out\n");
    goto cleanup;
  }

  for (size_t i = 0; i < count; i++) {
    out = -999;

    ret = dlist_get(&list, i, &out);
    passed = ret == 0 &&
             out == values[i] &&
             list.head == old_head &&
             list.tail == old_tail &&
             list.size == old_size;
    all_passed &= passed;

    if (passed) {
      printf("PASS: get_even_size_%zu\n", i);
    } else {
      fprintf(stderr, "FAIL: get_even_size_%zu\n", i);
      goto cleanup;
    }
  }

  if (dlist_pop_back(&list, NULL) != 0) {
    fprintf(stderr, "FAIL: get_setup\n");
    all_passed = false;
    goto cleanup;
  }

  old_head = list.head;
  old_tail = list.tail;
  old_size = list.size;

  for (size_t i = 0; i < count - 1; i++) {
    out = -999;

    ret = dlist_get(&list, i, &out);
    passed = ret == 0 &&
             out == values[i] &&
             list.head == old_head &&
             list.tail == old_tail &&
             list.size == old_size;
    all_passed &= passed;

    if (passed) {
      printf("PASS: get_odd_size_%zu\n", i);
    } else {
      fprintf(stderr, "FAIL: get_odd_size_%zu\n", i);
      goto cleanup;
    }
  }

  out = -999;

  ret = dlist_get(&list, list.size, &out);
  passed = ret == -1 &&
           out == -999 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size;
  all_passed &= passed;

  if (passed) {
    printf("PASS: get_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: get_out_of_range\n");
    goto cleanup;
  }

  out = -999;

  ret = dlist_get(&list, SIZE_MAX, &out);
  passed = ret == -1 &&
           out == -999 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size;
  all_passed &= passed;

  if (passed) {
    printf("PASS: get_max_index\n");
  } else {
    fprintf(stderr, "FAIL: get_max_index\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_set(void) {
  bool all_passed = true;
  struct dlist list = {0};

  int value = 0;

  int ret = dlist_set(NULL, 0, &value);
  bool passed = ret == -1;
  all_passed &= passed;

  if (passed) {
    printf("PASS: set_null_list\n");
  } else {
    fprintf(stderr, "FAIL: set_null_list\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: set_setup\n");
    return false;
  }

  ret = dlist_set(&list, 0, &value);
  passed = ret == -1 && dlist_is_in_empty_state(&list, sizeof(int));
  all_passed &= passed;

  if (passed) {
    printf("PASS: set_empty\n");
  } else {
    fprintf(stderr, "FAIL: set_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30, 40, 50};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: set_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;
  size_t old_size = list.size;

  ret = dlist_set(&list, 0, NULL);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: set_null_value\n");
  } else {
    fprintf(stderr, "FAIL: set_null_value\n");
    goto cleanup;
  }

  const int expected_first[] = {100, 20, 30, 40, 50};

  value = 100;

  ret = dlist_set(&list, 0, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           dlist_int_values_equal(&list, expected_first, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: set_first\n");
  } else {
    fprintf(stderr, "FAIL: set_first\n");
    goto cleanup;
  }

  const int expected_middle[] = {100, 20, 300, 40, 50};

  value = 300;

  ret = dlist_set(&list, 2, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           dlist_int_values_equal(&list, expected_middle, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: set_middle\n");
  } else {
    fprintf(stderr, "FAIL: set_middle\n");
    goto cleanup;
  }

  const int expected[] = {100, 20, 300, 40, 500};

  value = 500;

  ret = dlist_set(&list, count - 1, &value);
  passed = ret == 0 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           dlist_int_values_equal(&list, expected, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: set_last\n");
  } else {
    fprintf(stderr, "FAIL: set_last\n");
    goto cleanup;
  }

  value = -999;

  ret = dlist_set(&list, list.size, &value);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           dlist_int_values_equal(&list, expected, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: set_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: set_out_of_range\n");
    goto cleanup;
  }

  value = -999;

  ret = dlist_set(&list, SIZE_MAX, &value);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           list.size == old_size &&
           dlist_int_values_equal(&list, expected, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: set_max_index\n");
  } else {
    fprintf(stderr, "FAIL: set_max_index\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

/* Iteration */
static bool test_dlist_iteration(void) {
  bool all_passed = true;
  struct dlist list = {0};

  bool passed = dlist_begin(NULL) == NULL &&
                dlist_end(NULL) == NULL &&
                dlist_rbegin(NULL) == NULL &&
                dlist_rend(NULL) == NULL &&
                dlist_next(NULL) == NULL &&
                dlist_prev(NULL) == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: iteration_null_list\n");
  } else {
    fprintf(stderr, "FAIL: iteration_null_list\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: iteration_setup\n");
    all_passed = false;
    goto cleanup;
  }

  passed = dlist_begin(&list) == NULL &&
           dlist_end(&list) == NULL &&
           dlist_rbegin(&list) == NULL &&
           dlist_rend(&list) == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: iteration_empty\n");
  } else {
    fprintf(stderr, "FAIL: iteration_empty\n");
    goto cleanup;
  }

  int value = 10;

  if (dlist_push_back(&list, &value) != 0) {
    fprintf(stderr, "FAIL: iteration_setup\n");
    all_passed = false;
    goto cleanup;
  }

  passed = dlist_begin(&list) == list.head &&
           dlist_rbegin(&list) == list.tail &&
           dlist_begin(&list) == dlist_rbegin(&list) &&
           dlist_next(list.head) == NULL &&
           dlist_prev(list.tail) == NULL &&
           dlist_end(&list) == NULL &&
           dlist_rend(&list) == NULL &&
           dlist_is_in_singleton_state(&list, sizeof(int));
  all_passed &= passed;
  if (passed) {
    printf("PASS: iteration_singleton\n");
  } else {
    fprintf(stderr, "FAIL: iteration_singleton\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30, 40, 50};
  const size_t count = sizeof(values) / sizeof(values[0]);

  dlist_clear(&list);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: iteration_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *node = dlist_begin(&list);

  for (size_t i = 0; i < count; i++) {
    int out = 0;

    passed = dlist_node_get(&list, node, &out) == 0 && out == values[i];
    all_passed &= passed;

    if (passed) {
      printf("PASS: iteration_forward_%zu\n", i);
    } else {
      fprintf(stderr, "FAIL: iteration_forward_%zu\n", i);
      goto cleanup;
    }

    node = dlist_next(node);
  }

  passed = node == NULL && dlist_end(&list) == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: iteration_forward_end\n");
  } else {
    fprintf(stderr, "FAIL: iteration_forward_end\n");
    goto cleanup;
  }

  node = dlist_rbegin(&list);

  for (size_t i = 0; i < count; i++) {
    size_t index = count - 1 - i;
    int out = 0;

    passed = dlist_node_get(&list, node, &out) == 0 && out == values[index];
    all_passed &= passed;

    if (passed) {
      printf("PASS: iteration_reverse_%zu\n", index);
    } else {
      fprintf(stderr, "FAIL: iteration_reverse_%zu\n", index);
      goto cleanup;
    }

    node = dlist_prev(node);
  }

  passed = node == NULL && dlist_rend(&list) == NULL;
  all_passed &= passed;
  if (passed) {
    printf("PASS: iteration_reverse_end\n");
  } else {
    fprintf(stderr, "FAIL: iteration_reverse_end\n");
    goto cleanup;
  }

  node = dlist_begin(&list);

  for (size_t i = 0; i < count; i++) {
    if (node == NULL) {
      fprintf(stderr, "FAIL: iteration_bidirectional_%zu\n", i);
      all_passed = false;
      goto cleanup;
    }

    passed = true;

    if (node != list.head) {
      passed &= dlist_next(dlist_prev(node)) == node;
    }

    if (node != list.tail) {
      passed &= dlist_prev(dlist_next(node)) == node;
    }

    all_passed &= passed;

    if (passed) {
      printf("PASS: iteration_bidirectional_%zu\n", i);
    } else {
      fprintf(stderr, "FAIL: iteration_bidirectional_%zu\n", i);
      goto cleanup;
    }

    node = dlist_next(node);
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

/* Node Access */
static bool test_dlist_node_at(void) {
  bool all_passed = true;
  struct dlist list = {0};

  struct dlist_node *node = dlist_node_at(NULL, 0);
  bool passed = node == NULL;
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_at_null_list\n");
  } else {
    fprintf(stderr, "FAIL: node_at_null_list\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: node_at_setup\n");
    all_passed = false;
    goto cleanup;
  }

  node = dlist_node_at(&list, 0);
  passed = node == NULL;
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_at_empty\n");
  } else {
    fprintf(stderr, "FAIL: node_at_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30, 40, 50};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: node_at_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *expected_first = list.head;

  node = dlist_node_at(&list, 0);
  passed = node != NULL && node == expected_first;
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_at_first\n");
  } else {
    fprintf(stderr, "FAIL: node_at_first\n");
    goto cleanup;
  }

  struct dlist_node *expected_middle = dlist_next(dlist_next(list.head));

  node = dlist_node_at(&list, 2);
  passed = node != NULL && node == expected_middle;
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_at_middle\n");
  } else {
    fprintf(stderr, "FAIL: node_at_middle\n");
    goto cleanup;
  }

  struct dlist_node *expected_last = list.tail;

  node = dlist_node_at(&list, list.size - 1);
  passed = node != NULL && node == expected_last;
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_at_last\n");
  } else {
    fprintf(stderr, "FAIL: node_at_last\n");
    goto cleanup;
  }

  node = dlist_node_at(&list, list.size);
  passed = node == NULL;
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_at_out_of_range\n");
  } else {
    fprintf(stderr, "FAIL: node_at_out_of_range\n");
    goto cleanup;
  }

  node = dlist_node_at(&list, SIZE_MAX);
  passed = node == NULL;
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_at_max_index\n");
  } else {
    fprintf(stderr, "FAIL: node_at_max_index\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_node_get(void) {
  bool all_passed = true;
  struct dlist list = {0};

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: node_get_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: node_get_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *node = list.head;
  int out = -999;

  int ret = dlist_node_get(NULL, node, &out);
  bool passed = ret == -1 && out == -999;
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_get_null_list\n");
  } else {
    fprintf(stderr, "FAIL: node_get_null_list\n");
    goto cleanup;
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;

  ret = dlist_node_get(&list, NULL, &out);
  passed = ret == -1 &&
           out == -999 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_get_null_node\n");
  } else {
    fprintf(stderr, "FAIL: node_get_null_node\n");
    goto cleanup;
  }

  ret = dlist_node_get(&list, node, NULL);
  passed = ret == -1 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_get_null_out\n");
  } else {
    fprintf(stderr, "FAIL: node_get_null_out\n");
    goto cleanup;
  }

  node = list.head;

  ret = dlist_node_get(&list, node, &out);
  passed = ret == 0 &&
           out == 10 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_get_first\n");
  } else {
    fprintf(stderr, "FAIL: node_get_first\n");
    goto cleanup;
  }

  node = dlist_next(list.head);

  ret = dlist_node_get(&list, node, &out);
  passed = ret == 0 &&
           out == 20 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_get_middle\n");
  } else {
    fprintf(stderr, "FAIL: node_get_middle\n");
    goto cleanup;
  }

  node = list.tail;

  ret = dlist_node_get(&list, node, &out);
  passed = ret == 0 &&
           out == 30 &&
           list.head == old_head &&
           list.tail == old_tail &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_get_last\n");
  } else {
    fprintf(stderr, "FAIL: node_get_last\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_node_set(void) {
  bool all_passed = true;
  struct dlist list = {0};

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: node_set_setup\n");
    all_passed = false;
    goto cleanup;
  }

  const int values[] = {10, 20, 30};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: node_set_setup\n");
      all_passed = false;
      goto cleanup;
    }
  }

  struct dlist_node *first = dlist_begin(&list);
  struct dlist_node *middle = dlist_next(first);
  struct dlist_node *last = dlist_rbegin(&list);

  int ret = dlist_node_set(NULL, first, &(int){100});
  bool passed = ret == -1 &&
                list.head == first &&
                list.tail == last &&
                dlist_next(first) == middle &&
                dlist_prev(last) == middle &&
                dlist_int_values_equal(&list, values, count);
  all_passed &= passed;
  if (passed) {
    printf("PASS: node_set_null_list\n");
  } else {
    fprintf(stderr, "FAIL: node_set_null_list\n");
    goto cleanup;
  }

  ret = dlist_node_set(&list, NULL, &(int){100});
  passed = ret == -1 &&
           list.head == first &&
           list.tail == last &&
           dlist_next(first) == middle &&
           dlist_prev(last) == middle &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_set_null_node\n");
  } else {
    fprintf(stderr, "FAIL: node_set_null_node\n");
    goto cleanup;
  }

  ret = dlist_node_set(&list, first, NULL);
  passed = ret == -1 &&
           list.head == first &&
           list.tail == last &&
           dlist_next(first) == middle &&
           dlist_prev(last) == middle &&
           dlist_int_values_equal(&list, values, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_set_null_value\n");
  } else {
    fprintf(stderr, "FAIL: node_set_null_value\n");
    goto cleanup;
  }

  const int expected_first[] = {100, 20, 30};

  ret = dlist_node_set(&list, first, &(int){100});
  passed = ret == 0 &&
           list.head == first &&
           list.tail == last &&
           dlist_next(first) == middle &&
           dlist_prev(last) == middle &&
           dlist_int_values_equal(&list, expected_first, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_set_first\n");
  } else {
    fprintf(stderr, "FAIL: node_set_first\n");
    goto cleanup;
  }

  const int expected_middle[] = {100, 200, 30};

  ret = dlist_node_set(&list, middle, &(int){200});
  passed = ret == 0 &&
           list.head == first &&
           list.tail == last &&
           dlist_next(first) == middle &&
           dlist_prev(last) == middle &&
           dlist_int_values_equal(&list, expected_middle, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_set_middle\n");
  } else {
    fprintf(stderr, "FAIL: node_set_middle\n");
    goto cleanup;
  }

  const int expected_last[] = {100, 200, 300};

  ret = dlist_node_set(&list, last, &(int){300});
  passed = ret == 0 &&
           list.head == first &&
           list.tail == last &&
           dlist_next(first) == middle &&
           dlist_prev(last) == middle &&
           dlist_int_values_equal(&list, expected_last, count);
  all_passed &= passed;

  if (passed) {
    printf("PASS: node_set_last\n");
  } else {
    fprintf(stderr, "FAIL: node_set_last\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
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

static bool test_dlist_find(void) {
  bool success = false;
  struct dlist list = {0};

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: find_setup\n");
    goto cleanup;
  }

  struct dlist_node *found = dlist_find(&list, &(int){10}, int_equal);
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_empty\n");
    goto cleanup;
  }

  const int values[] = {10, 20, 30, 20, 40};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: find_setup\n");
      success = false;
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;

  found = dlist_find(NULL, &(int){10}, int_equal);
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_null_list\n");
    goto cleanup;
  }

  found = dlist_find(&list, NULL, int_equal);
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_null_value\n");
    goto cleanup;
  }

  found = dlist_find(&list, &(int){10}, NULL);
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_null_equal\n");
    goto cleanup;
  }

  found = dlist_find(&list, &(int){10}, int_equal);
  success = found != NULL && found == dlist_node_at(&list, 0);
  if (!success) {
    fprintf(stderr, "FAIL: find_first\n");
    goto cleanup;
  }

  found = dlist_find(&list, &(int){30}, int_equal);
  success = found != NULL && found == dlist_node_at(&list, 2);
  if (!success) {
    fprintf(stderr, "FAIL: find_middle\n");
    goto cleanup;
  }

  found = dlist_find(&list, &(int){40}, int_equal);
  success = found != NULL && found == dlist_node_at(&list, list.size - 1);
  if (!success) {
    fprintf(stderr, "FAIL: find_last\n");
    goto cleanup;
  }

  found = dlist_find(&list, &(int){99}, int_equal);
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_not_found\n");
    goto cleanup;
  }

  found = dlist_find(&list, &(int){20}, int_equal);
  success = found != NULL && found == dlist_node_at(&list, 1);
  if (!success) {
    fprintf(stderr, "FAIL: find_duplicate\n");
    goto cleanup;
  }

  success = list.head == old_head &&
            list.tail == old_tail &&
            dlist_int_values_equal(&list, values, count);
  if (!success) {
    fprintf(stderr, "FAIL: find_unchanged\n");
    goto cleanup;
  }

  printf("PASS: find\n");

  success = true;

cleanup:
  dlist_destroy(&list);
  return success;
}

static bool int_greater_than(const void *element, void *context) {
  int target;
  int threshold;

  memcpy(&target, element, sizeof(target));
  memcpy(&threshold, context, sizeof(threshold));

  return target > threshold;
}

static bool int_is_even(const void *element, void *context) {
  (void)context;

  int target;
  memcpy(&target, element, sizeof(target));

  return target % 2 == 0;
}

static bool test_dlist_find_if(void) {
  bool success = false;
  struct dlist list = {0};

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: find_if_setup\n");
    goto cleanup;
  }

  struct dlist_node *found = dlist_find_if(&list, int_greater_than, &(int){10});
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_if_empty\n");
    goto cleanup;
  }

  const int values[] = {11, 21, 30, 41, 50};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: find_if_setup\n");
      success = false;
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;

  found = dlist_find_if(NULL, int_greater_than, &(int){10});
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_if_null_list\n");
    goto cleanup;
  }

  found = dlist_find_if(&list, NULL, &(int){10});
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_if_null_predicate\n");
    goto cleanup;
  }

  found = dlist_find_if(&list, int_greater_than, &(int){10});
  success = found != NULL && found == dlist_node_at(&list, 0);
  if (!success) {
    fprintf(stderr, "FAIL: find_if_first\n");
    goto cleanup;
  }

  found = dlist_find_if(&list, int_greater_than, &(int){25});
  success = found != NULL && found == dlist_node_at(&list, 2);
  if (!success) {
    fprintf(stderr, "FAIL: find_if_middle\n");
    goto cleanup;
  }

  found = dlist_find_if(&list, int_greater_than, &(int){45});
  success = found != NULL && found == dlist_node_at(&list, list.size - 1);
  if (!success) {
    fprintf(stderr, "FAIL: find_if_last\n");
    goto cleanup;
  }

  found = dlist_find_if(&list, int_greater_than, &(int){50});
  success = found == NULL;
  if (!success) {
    fprintf(stderr, "FAIL: find_if_not_found\n");
    goto cleanup;
  }

  found = dlist_find_if(&list, int_is_even, NULL);
  success = found != NULL && found == dlist_node_at(&list, 2);
  if (!success) {
    fprintf(stderr, "FAIL: find_if_null_context\n");
    goto cleanup;
  }

  success = list.head == old_head &&
            list.tail == old_tail &&
            dlist_int_values_equal(&list, values, count);
  if (!success) {
    fprintf(stderr, "FAIL: find_if_unchanged\n");
    goto cleanup;
  }

  printf("PASS: find_if\n");

  success = true;

cleanup:
  dlist_destroy(&list);
  return success;
}

struct int_visit_context {
  int *values;
  size_t capacity;
  size_t count;
  bool overflow;
};

static void int_record(const void *element, void *context) {
  struct int_visit_context *ctx = context;
  if (ctx->count >= ctx->capacity) {
    ctx->overflow = true;
    return;
  }

  memcpy(&ctx->values[ctx->count], element, sizeof(int));
  ctx->count++;
}

static size_t null_context_visits;

static void int_count_null_context(const void *element, void *context) {
  (void)element;

  if (context == NULL) {
    null_context_visits++;
  }
}

static bool test_dlist_foreach(void) {
  bool success = false;
  struct dlist list = {0};

  const int values[] = {10, 20, 30, 40, 50};
  const size_t count = sizeof(values) / sizeof(values[0]);

  int visited[sizeof(values) / sizeof(values[0])] = {0};

  struct int_visit_context ctx = {
      .values = visited,
      .capacity = count,
      .count = 0,
      .overflow = false,
  };

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: foreach_setup\n");
    goto cleanup;
  }

  int ret = dlist_foreach(&list, int_record, &ctx);

  if (ret != 0 || ctx.count != 0 || ctx.overflow) {
    fprintf(stderr, "FAIL: foreach_empty\n");
    goto cleanup;
  }

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: foreach_setup\n");
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;

  ret = dlist_foreach(NULL, int_record, &ctx);

  if (ret != -1 || ctx.count != 0 || ctx.overflow) {
    fprintf(stderr, "FAIL: foreach_null_list\n");
    goto cleanup;
  }

  ret = dlist_foreach(&list, NULL, &ctx);

  if (ret != -1 || ctx.count != 0 || ctx.overflow) {
    fprintf(stderr, "FAIL: foreach_null_visit\n");
    goto cleanup;
  }

  ret = dlist_foreach(&list, int_record, &ctx);

  if (ret != 0 || ctx.count != count || ctx.overflow) {
    fprintf(stderr, "FAIL: foreach_nonempty\n");
    goto cleanup;
  }

  for (size_t i = 0; i < count; i++) {
    if (ctx.values[i] != values[i]) {
      fprintf(stderr, "FAIL: foreach_nonempty_%zu\n", i);
      goto cleanup;
    }
  }

  null_context_visits = 0;

  ret = dlist_foreach(&list, int_count_null_context, NULL);

  if (ret != 0 || null_context_visits != count) {
    fprintf(stderr, "FAIL: foreach_null_context\n");
    goto cleanup;
  }

  if (list.head != old_head ||
      list.tail != old_tail ||
      !dlist_int_values_equal(&list, values, count)) {
    fprintf(stderr, "FAIL: foreach_unchanged\n");
    goto cleanup;
  }

  printf("PASS: foreach\n");

  success = true;

cleanup:
  dlist_destroy(&list);
  return success;
}

static bool test_dlist_reverse(void) {
  bool success = false;
  struct dlist list = {0};

  int ret = dlist_reverse(NULL);

  if (ret != -1) {
    fprintf(stderr, "FAIL: reverse_null_list\n");
    goto cleanup;
  }

  ret = dlist_reverse(&list);

  if (ret != -1 || !dlist_is_in_empty_state(&list, 0)) {
    fprintf(stderr, "FAIL: reverse_uninitialized\n");
    goto cleanup;
  }

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: reverse_setup\n");
    goto cleanup;
  }

  ret = dlist_reverse(&list);

  if (ret != 0 || !dlist_is_in_empty_state(&list, sizeof(int))) {
    fprintf(stderr, "FAIL: reverse_empty\n");
    goto cleanup;
  }

  if (dlist_push_back(&list, &(int){10}) != 0) {
    fprintf(stderr, "FAIL: reverse_setup\n");
    goto cleanup;
  }

  struct dlist_node *node = list.head;

  ret = dlist_reverse(&list);

  if (ret != 0 ||
      !dlist_is_in_singleton_state(&list, sizeof(int)) ||
      list.head != node ||
      dlist_prev(node) != NULL ||
      dlist_next(node) != NULL ||
      !dlist_int_values_equal(&list, &(int){10}, 1)) {
    fprintf(stderr, "FAIL: reverse_singleton\n");
    goto cleanup;
  }

  dlist_clear(&list);

  const int values[] = {10, 20, 30, 40};
  const int reversed[] = {40, 30, 20, 10};

  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: reverse_setup\n");
      goto cleanup;
    }
  }

  struct dlist_node *first = dlist_begin(&list);
  struct dlist_node *second = dlist_next(first);
  struct dlist_node *third = dlist_next(second);
  struct dlist_node *fourth = dlist_next(third);

  ret = dlist_reverse(&list);

  if (ret != 0 ||
      !dlist_int_values_equal(&list, reversed, count) ||
      list.head != fourth ||
      list.tail != first ||
      dlist_prev(fourth) != NULL ||
      dlist_next(fourth) != third ||
      dlist_prev(third) != fourth ||
      dlist_next(third) != second ||
      dlist_prev(second) != third ||
      dlist_next(second) != first ||
      dlist_prev(first) != second ||
      dlist_next(first) != NULL) {
    fprintf(stderr, "FAIL: reverse_nonempty\n");
    goto cleanup;
  }

  ret = dlist_reverse(&list);

  if (ret != 0 ||
      !dlist_int_values_equal(&list, values, count) ||
      list.head != first ||
      list.tail != fourth ||
      dlist_prev(fourth) != third ||
      dlist_next(fourth) != NULL ||
      dlist_prev(third) != second ||
      dlist_next(third) != fourth ||
      dlist_prev(second) != first ||
      dlist_next(second) != third ||
      dlist_prev(first) != NULL ||
      dlist_next(first) != second) {
    fprintf(stderr, "FAIL: reverse_twice\n");
    goto cleanup;
  }

  printf("PASS: reverse\n");

  success = true;

cleanup:
  dlist_destroy(&list);
  return success;
}

static bool test_dlist_concat(void) {
  bool success = false;
  struct dlist dst = {0};
  struct dlist src = {0};
  struct dlist empty = {0};
  struct dlist zero = {0};
  struct dlist other = {0};

  if (dlist_init(&dst, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    goto cleanup;
  }

  if (dlist_init(&src, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    goto cleanup;
  }

  if (dlist_init(&empty, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    goto cleanup;
  }

  if (dlist_init(&other, sizeof(unsigned char)) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    goto cleanup;
  }

  int ret = dlist_concat(&dst, &src);

  if (ret != 0 ||
      !dlist_is_in_empty_state(&dst, sizeof(int)) ||
      !dlist_is_in_empty_state(&src, sizeof(int))) {
    fprintf(stderr, "FAIL: concat_both_empty\n");
    goto cleanup;
  }

  const int dst_values[] = {10, 20};
  const int src_values[] = {30, 40};
  const size_t dst_count = sizeof(dst_values) / sizeof(dst_values[0]);
  const size_t src_count = sizeof(src_values) / sizeof(src_values[0]);

  const int expected[] = {10, 20, 30, 40};
  const size_t count = sizeof(expected) / sizeof(expected[0]);

  for (size_t i = 0; i < dst_count; i++) {
    if (dlist_push_back(&dst, &dst_values[i]) != 0) {
      fprintf(stderr, "FAIL: concat_setup\n");
      goto cleanup;
    }
  }

  for (size_t i = 0; i < src_count; i++) {
    if (dlist_push_back(&src, &src_values[i]) != 0) {
      fprintf(stderr, "FAIL: concat_setup\n");
      goto cleanup;
    }
  }

  struct dlist_node *dst_first = dlist_begin(&dst);
  struct dlist_node *dst_second = dlist_next(dst_first);

  struct dlist_node *src_first = dlist_begin(&src);
  struct dlist_node *src_second = dlist_next(src_first);

  ret = dlist_concat(NULL, &src);

  if (ret != -1 ||
      !dlist_int_values_equal(&src, src_values, src_count) ||
      src.head != src_first ||
      src.tail != src_second) {
    fprintf(stderr, "FAIL: concat_null_dst\n");
    goto cleanup;
  }

  ret = dlist_concat(&dst, NULL);

  if (ret != -1 ||
      !dlist_int_values_equal(&dst, dst_values, dst_count) ||
      dst.head != dst_first ||
      dst.tail != dst_second) {
    fprintf(stderr, "FAIL: concat_null_src\n");
    goto cleanup;
  }

  ret = dlist_concat(&dst, &dst);

  if (ret != -1 ||
      !dlist_int_values_equal(&dst, dst_values, dst_count) ||
      dst.head != dst_first ||
      dst.tail != dst_second) {
    fprintf(stderr, "FAIL: concat_self\n");
    goto cleanup;
  }

  ret = dlist_concat(&zero, &src);

  if (ret != -1 ||
      !dlist_is_in_empty_state(&zero, 0) ||
      !dlist_int_values_equal(&src, src_values, src_count) ||
      src.head != src_first ||
      src.tail != src_second) {
    fprintf(stderr, "FAIL: concat_uninitialized_dst\n");
    goto cleanup;
  }

  ret = dlist_concat(&dst, &zero);

  if (ret != -1 ||
      !dlist_is_in_empty_state(&zero, 0) ||
      !dlist_int_values_equal(&dst, dst_values, dst_count) ||
      dst.head != dst_first ||
      dst.tail != dst_second) {
    fprintf(stderr, "FAIL: concat_uninitialized_src\n");
    goto cleanup;
  }

  if (dlist_push_back(&other, &(unsigned char){0xAB}) != 0) {
    fprintf(stderr, "FAIL: concat_setup\n");
    goto cleanup;
  }

  unsigned char out = 0;

  ret = dlist_concat(&dst, &other);

  if (ret != -1 ||
      !dlist_is_in_singleton_state(&other, sizeof(out)) ||
      dlist_front(&other, &out) != 0 ||
      out != 0xAB ||
      !dlist_int_values_equal(&dst, dst_values, dst_count) ||
      dst.head != dst_first ||
      dst.tail != dst_second) {
    fprintf(stderr, "FAIL: concat_size_mismatch\n");
    goto cleanup;
  }

  ret = dlist_concat(&empty, &src);

  if (ret != 0 ||
      !dlist_is_in_empty_state(&src, sizeof(int)) ||
      !dlist_int_values_equal(&empty, src_values, src_count) ||
      empty.head != src_first ||
      empty.tail != src_second) {
    fprintf(stderr, "FAIL: concat_empty_dst\n");
    goto cleanup;
  }

  if (dlist_concat(&src, &empty) != 0) {
    fprintf(stderr, "FAIL: concat_restore\n");
    goto cleanup;
  }

  ret = dlist_concat(&dst, &empty);

  if (ret != 0 ||
      !dlist_is_in_empty_state(&empty, sizeof(int)) ||
      !dlist_int_values_equal(&dst, dst_values, dst_count) ||
      dst.head != dst_first ||
      dst.tail != dst_second) {
    fprintf(stderr, "FAIL: concat_empty_src\n");
    goto cleanup;
  }

  ret = dlist_concat(&dst, &src);

  if (ret != 0 ||
      !dlist_int_values_equal(&dst, expected, count) ||
      !dlist_is_in_empty_state(&src, sizeof(int)) ||
      dst.head != dst_first ||
      dst.tail != src_second ||
      dlist_prev(dst_first) != NULL ||
      dlist_next(dst_first) != dst_second ||
      dlist_prev(dst_second) != dst_first ||
      dlist_next(dst_second) != src_first ||
      dlist_prev(src_first) != dst_second ||
      dlist_next(src_first) != src_second ||
      dlist_prev(src_second) != src_first ||
      dlist_next(src_second) != NULL) {
    fprintf(stderr, "FAIL: concat_nonempty\n");
    goto cleanup;
  }

  const int expected_reuse[] = {99};

  ret = dlist_push_back(&src, &(int){99});

  if (ret != 0 ||
      !dlist_is_in_singleton_state(&src, sizeof(int)) ||
      !dlist_int_values_equal(&src, expected_reuse, 1) ||
      !dlist_int_values_equal(&dst, expected, count) ||
      dst.head != dst_first ||
      dst.tail != src_second ||
      dlist_prev(dst_first) != NULL ||
      dlist_next(dst_first) != dst_second ||
      dlist_prev(dst_second) != dst_first ||
      dlist_next(dst_second) != src_first ||
      dlist_prev(src_first) != dst_second ||
      dlist_next(src_first) != src_second ||
      dlist_prev(src_second) != src_first ||
      dlist_next(src_second) != NULL) {
    fprintf(stderr, "FAIL: concat_reuse\n");
    goto cleanup;
  }

  printf("PASS: concat\n");

  success = true;

cleanup:
  dlist_destroy(&dst);
  dlist_destroy(&src);
  dlist_destroy(&empty);
  dlist_destroy(&other);
  return success;
}

/* Mixed operations */
static bool test_dlist_forward_order(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: forward_setup\n");
    return false;
  }

  const int values[] = {10, 20, 30, 40};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    int ret = dlist_push_back(&list, &values[i]);

    if (ret != 0 || dlist_size(&list) != i + 1) {
      fprintf(stderr, "FAIL: forward_push_%d\n", values[i]);
      all_passed = false;
      goto cleanup;
    }

    printf("PASS: forward_push_%d\n", values[i]);
  }

  for (size_t i = 0; i < count; i++) {
    int out = -999;
    int expected = values[i];

    int ret = dlist_pop_front(&list, &out);

    bool passed = ret == 0 && out == expected && list.size == count - i - 1;

    all_passed &= passed;

    if (passed) {
      printf("PASS: forward_pop_%d\n", expected);
    } else {
      fprintf(stderr, "FAIL: forward_pop_%d\n", expected);
      goto cleanup;
    }
  }

  if (!dlist_is_in_empty_state(&list, sizeof(int))) {
    fprintf(stderr, "FAIL: forward_final_state\n");
    all_passed = false;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_reverse_order(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: reverse_setup\n");
    return false;
  }

  const int values[] = {10, 20, 30, 40};
  const size_t count = sizeof(values) / sizeof(values[0]);

  for (size_t i = 0; i < count; i++) {
    int ret = dlist_push_back(&list, &values[i]);

    if (ret != 0 || dlist_size(&list) != i + 1) {
      fprintf(stderr, "FAIL: reverse_push_%d\n", values[i]);
      all_passed = false;
      goto cleanup;
    }

    printf("PASS: reverse_push_%d\n", values[i]);
  }

  for (size_t i = 0; i < count; i++) {
    int out = -999;
    int expected = values[count - i - 1];

    int ret = dlist_pop_back(&list, &out);

    bool passed = ret == 0 && out == expected && list.size == count - i - 1;

    all_passed &= passed;

    if (passed) {
      printf("PASS: reverse_pop_%d\n", expected);
    } else {
      fprintf(stderr, "FAIL: reverse_pop_%d\n", expected);
      goto cleanup;
    }
  }

  if (!dlist_is_in_empty_state(&list, sizeof(int))) {
    fprintf(stderr, "FAIL: reverse_final_state\n");
    all_passed = false;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_mixed_operation(void) {
  enum dlist_operation {
    PUSH_FRONT,
    PUSH_BACK,
    POP_FRONT,
    POP_BACK,
  };

  struct dlist_operation_step {
    enum dlist_operation operation;
    int value;
    size_t expected_size;
  };

  const struct dlist_operation_step steps[] = {
      {PUSH_BACK, 20, 1}, {PUSH_FRONT, 10, 2}, {PUSH_BACK, 30, 3},
      {PUSH_FRONT, 5, 4}, {POP_FRONT, 5, 3},   {POP_BACK, 30, 2},
      {PUSH_BACK, 40, 3}, {PUSH_FRONT, 1, 4},  {POP_BACK, 40, 3},
      {POP_FRONT, 1, 2},  {POP_BACK, 20, 1},   {POP_FRONT, 10, 0},
  };

  const size_t count = sizeof(steps) / sizeof(steps[0]);

  bool all_passed = true;

  struct dlist list;
  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: mixed_setup\n");
    return false;
  }

  for (size_t i = 0; i < count; i++) {
    const struct dlist_operation_step *step = &steps[i];

    int out = -999;
    int ret = -1;

    switch (step->operation) {
    case PUSH_FRONT:
      ret = dlist_push_front(&list, &step->value);
      break;
    case PUSH_BACK:
      ret = dlist_push_back(&list, &step->value);
      break;
    case POP_FRONT:
      ret = dlist_pop_front(&list, &out);
      break;
    case POP_BACK:
      ret = dlist_pop_back(&list, &out);
      break;
    default:
      break;
    }

    bool passed = ret == 0 && dlist_size(&list) == step->expected_size;
    if (step->operation == POP_FRONT || step->operation == POP_BACK) {
      passed &= out == step->value;
    }

    if (step->expected_size == 0) {
      passed &= dlist_is_in_empty_state(&list, sizeof(int));
    } else if (step->expected_size == 1) {
      passed &= dlist_is_in_singleton_state(&list, sizeof(int));
    }

    if (passed) {
      printf("PASS: mixed_step_%zu\n", i + 1);
    } else {
      fprintf(stderr, "FAIL: mixed_step_%zu\n", i + 1);
      all_passed = false;
      goto cleanup;
    }
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

/* Generic element types */
static bool test_dlist_unsigned_char(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(unsigned char)) != 0) {
    fprintf(stderr, "FAIL: unsigned_char_setup\n");
    return false;
  }

  unsigned char value = 0xAB;
  unsigned char out = 0;

  int ret = dlist_push_front(&list, &value);
  bool passed =
      ret == 0 && dlist_is_in_singleton_state(&list, sizeof(unsigned char));
  all_passed &= passed;
  if (passed) {
    printf("PASS: unsigned_char_push_front\n");
  } else {
    fprintf(stderr, "FAIL: unsigned_char_push_front\n");
    goto cleanup;
  }

  ret = dlist_pop_back(&list, &out);
  passed = ret == 0 &&
           out == value &&
           dlist_is_in_empty_state(&list, sizeof(unsigned char));
  all_passed &= passed;
  if (passed) {
    printf("PASS: unsigned_char_pop_back\n");
  } else {
    fprintf(stderr, "FAIL: unsigned_char_pop_back\n");
    goto cleanup;
  }

  out = 0;

  ret = dlist_insert(&list, 0, &value);
  passed =
      ret == 0 && dlist_is_in_singleton_state(&list, sizeof(unsigned char));
  all_passed &= passed;
  if (passed) {
    printf("PASS: unsigned_char_insert\n");
  } else {
    fprintf(stderr, "FAIL: unsigned_char_insert\n");
    goto cleanup;
  }

  ret = dlist_erase(&list, 0, &out);
  passed = ret == 0 &&
           out == value &&
           dlist_is_in_empty_state(&list, sizeof(unsigned char));
  all_passed &= passed;
  if (passed) {
    printf("PASS: unsigned_char_erase\n");
  } else {
    fprintf(stderr, "FAIL: unsigned_char_erase\n");
    goto cleanup;
  }

  value = 0xAB;
  out = 0;

  if (dlist_push_back(&list, &value) != 0) {
    fprintf(stderr, "FAIL: unsigned_char_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct dlist_node *node = dlist_begin(&list);

  ret = dlist_node_get(&list, node, &out);
  passed = ret == 0 &&
           out == (unsigned char)0xAB &&
           list.head == node &&
           list.tail == node &&
           dlist_is_in_singleton_state(&list, sizeof(unsigned char));
  all_passed &= passed;
  if (passed) {
    printf("PASS: unsigned_char_node_get\n");
  } else {
    fprintf(stderr, "FAIL: unsigned_char_node_get\n");
    goto cleanup;
  }

  value = (unsigned char)0xCD;

  ret = dlist_node_set(&list, node, &value);
  passed = ret == 0 &&
           dlist_node_get(&list, node, &out) == 0 &&
           out == value &&
           list.head == node &&
           list.tail == node &&
           dlist_is_in_singleton_state(&list, sizeof(unsigned char));
  all_passed &= passed;
  if (passed) {
    printf("PASS: unsigned_char_node_set\n");
  } else {
    fprintf(stderr, "FAIL: unsigned_char_node_set\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_double(void) {
  bool all_passed = true;
  struct dlist list;
  if (dlist_init(&list, sizeof(double)) != 0) {
    fprintf(stderr, "FAIL: double_setup\n");
    return false;
  }

  double value = 3.25;
  double out = 0.0;

  int ret = dlist_push_back(&list, &value);
  bool passed = ret == 0 && dlist_is_in_singleton_state(&list, sizeof(double));
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_push_back\n");
  } else {
    fprintf(stderr, "FAIL: double_push_back\n");
    goto cleanup;
  }

  ret = dlist_pop_front(&list, &out);
  passed = ret == 0 &&
           out == value &&
           dlist_is_in_empty_state(&list, sizeof(double));
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_pop_front\n");
  } else {
    fprintf(stderr, "FAIL: double_pop_front\n");
    goto cleanup;
  }

  out = 0.0;

  ret = dlist_insert(&list, 0, &value);
  passed = ret == 0 && dlist_is_in_singleton_state(&list, sizeof(double));
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_insert\n");
  } else {
    fprintf(stderr, "FAIL: double_insert\n");
    goto cleanup;
  }

  ret = dlist_erase(&list, 0, &out);
  passed = ret == 0 &&
           out == value &&
           dlist_is_in_empty_state(&list, sizeof(double));
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_erase\n");
  } else {
    fprintf(stderr, "FAIL: double_erase\n");
    goto cleanup;
  }

  value = 3.25;
  out = 0.0;

  if (dlist_push_back(&list, &value) != 0) {
    fprintf(stderr, "FAIL: double_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct dlist_node *node = dlist_begin(&list);

  ret = dlist_node_get(&list, node, &out);
  passed = ret == 0 &&
           out == value &&
           list.head == node &&
           list.tail == node &&
           dlist_is_in_singleton_state(&list, sizeof(double));
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_node_get\n");
  } else {
    fprintf(stderr, "FAIL: double_node_get\n");
    goto cleanup;
  }

  value = 7.75;

  ret = dlist_node_set(&list, node, &value);
  passed = ret == 0 &&
           dlist_node_get(&list, node, &out) == 0 &&
           out == value &&
           list.head == node &&
           list.tail == node &&
           dlist_is_in_singleton_state(&list, sizeof(double));
  all_passed &= passed;
  if (passed) {
    printf("PASS: double_node_set\n");
  } else {
    fprintf(stderr, "FAIL: double_node_set\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_struct(void) {
  struct point {
    double x;
    double y;
  };

  bool all_passed = true;

  struct dlist list;
  if (dlist_init(&list, sizeof(struct point)) != 0) {
    fprintf(stderr, "FAIL: struct_setup\n");
    return false;
  }

  struct point value = {
      .x = 1.25,
      .y = -9.5,
  };

  struct point out = {0};

  int ret = dlist_push_back(&list, &value);
  bool passed =
      ret == 0 && dlist_is_in_singleton_state(&list, sizeof(struct point));
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_push_back\n");
  } else {
    fprintf(stderr, "FAIL: struct_push_back\n");
    goto cleanup;
  }

  value.x = 0.0;
  value.y = 0.0;

  ret = dlist_pop_front(&list, &out);
  passed = ret == 0 &&
           out.x == 1.25 &&
           out.y == -9.5 &&
           dlist_is_in_empty_state(&list, sizeof(struct point));
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_pop_front\n");
  } else {
    fprintf(stderr, "FAIL: struct_pop_front\n");
    goto cleanup;
  }

  value = (struct point){
      .x = 1.25,
      .y = -9.5,
  };

  out = (struct point){0};

  ret = dlist_insert(&list, 0, &value);
  passed = ret == 0 && dlist_is_in_singleton_state(&list, sizeof(struct point));
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_insert\n");
  } else {
    fprintf(stderr, "FAIL: struct_insert\n");
    goto cleanup;
  }

  value = (struct point){0};

  ret = dlist_erase(&list, 0, &out);
  passed = ret == 0 &&
           out.x == 1.25 &&
           out.y == -9.5 &&
           dlist_is_in_empty_state(&list, sizeof(struct point));
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_erase\n");
  } else {
    fprintf(stderr, "FAIL: struct_erase\n");
    goto cleanup;
  }

  value = (struct point){
      .x = 1.25,
      .y = -9.5,
  };

  out = (struct point){0};

  if (dlist_push_back(&list, &value) != 0) {
    fprintf(stderr, "FAIL: struct_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct dlist_node *node = dlist_begin(&list);

  ret = dlist_node_get(&list, node, &out);
  passed = ret == 0 &&
           out.x == value.x &&
           out.y == value.y &&
           list.head == node &&
           list.tail == node &&
           dlist_is_in_singleton_state(&list, sizeof(struct point));
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_node_get\n");
  } else {
    fprintf(stderr, "FAIL: struct_node_get\n");
    goto cleanup;
  }

  value = (struct point){
      .x = 2.5,
      .y = 4.75,
  };

  ret = dlist_node_set(&list, node, &value);
  passed = ret == 0 &&
           dlist_node_get(&list, node, &out) == 0 &&
           out.x == value.x &&
           out.y == value.y &&
           list.head == node &&
           list.tail == node &&
           dlist_is_in_singleton_state(&list, sizeof(struct point));
  all_passed &= passed;
  if (passed) {
    printf("PASS: struct_node_set\n");
  } else {
    fprintf(stderr, "FAIL: struct_node_set\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_pointer(void) {
  bool all_passed = true;

  struct dlist list;
  if (dlist_init(&list, sizeof(int *)) != 0) {
    fprintf(stderr, "FAIL: pointer_setup\n");
    return false;
  }

  int number = 42;
  int *value = &number;
  int *out = NULL;

  int ret = dlist_push_back(&list, &value);
  bool passed = ret == 0 && dlist_is_in_singleton_state(&list, sizeof(int *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_push_back\n");
  } else {
    fprintf(stderr, "FAIL: pointer_push_back\n");
    goto cleanup;
  }

  number = 100;
  value = NULL;

  ret = dlist_pop_front(&list, &out);
  passed = ret == 0 &&
           out == &number &&
           *out == 100 &&
           dlist_is_in_empty_state(&list, sizeof(int *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_pop_front\n");
  } else {
    fprintf(stderr, "FAIL: pointer_pop_front\n");
    goto cleanup;
  }

  number = 42;
  value = &number;
  out = NULL;

  ret = dlist_insert(&list, 0, &value);
  passed = ret == 0 && dlist_is_in_singleton_state(&list, sizeof(int *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_insert\n");
  } else {
    fprintf(stderr, "FAIL: pointer_insert\n");
    goto cleanup;
  }

  number = 100;
  value = NULL;

  ret = dlist_erase(&list, 0, &out);
  passed = ret == 0 &&
           out == &number &&
           *out == 100 &&
           dlist_is_in_empty_state(&list, sizeof(int *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_erase\n");
  } else {
    fprintf(stderr, "FAIL: pointer_erase\n");
    goto cleanup;
  }

  int first = 10;
  int second = 20;

  out = NULL;

  int *initial = &first;
  int *replacement = &second;

  if (dlist_push_back(&list, &initial) != 0) {
    fprintf(stderr, "FAIL: pointer_setup\n");
    all_passed = false;
    goto cleanup;
  }

  struct dlist_node *node = dlist_begin(&list);

  ret = dlist_node_get(&list, node, &out);
  passed = ret == 0 &&
           out == initial &&
           list.head == node &&
           list.tail == node &&
           dlist_is_in_singleton_state(&list, sizeof(int *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_node_get\n");
  } else {
    fprintf(stderr, "FAIL: pointer_node_get\n");
    goto cleanup;
  }

  ret = dlist_node_set(&list, node, &replacement);
  passed = ret == 0 &&
           dlist_node_get(&list, node, &out) == 0 &&
           out == replacement &&
           list.head == node &&
           list.tail == node &&
           dlist_is_in_singleton_state(&list, sizeof(int *));
  all_passed &= passed;
  if (passed) {
    printf("PASS: pointer_node_set\n");
  } else {
    fprintf(stderr, "FAIL: pointer_node_set\n");
    goto cleanup;
  }

cleanup:
  dlist_destroy(&list);
  return all_passed;
}

static bool test_dlist_node_access_iteration(void) {
  bool success = false;
  struct dlist list = {0};

  const int values[] = {10, 20, 30, 40, 50};
  const int expected_forward[] = {20, 40, 60, 80, 100};
  const int expected_reverse[] = {21, 41, 61, 81, 101};

  const size_t count = sizeof(values) / sizeof(values[0]);

  if (dlist_init(&list, sizeof(int)) != 0) {
    fprintf(stderr, "FAIL: node_access_iteration_setup\n");
    goto cleanup;
  }

  for (size_t i = 0; i < count; i++) {
    if (dlist_push_back(&list, &values[i]) != 0) {
      fprintf(stderr, "FAIL: node_access_iteration_setup\n");
      goto cleanup;
    }
  }

  struct dlist_node *old_head = list.head;
  struct dlist_node *old_tail = list.tail;

  struct dlist_node *node = dlist_begin(&list);

  for (size_t i = 0; i < count; i++) {
    int value = 0;

    if (node == NULL ||
        dlist_node_get(&list, node, &value) != 0 ||
        value != values[i]) {
      fprintf(stderr, "FAIL: node_access_iteration_forward_%zu\n", i);
      goto cleanup;
    }

    value *= 2;

    if (dlist_node_set(&list, node, &value) != 0) {
      fprintf(stderr, "FAIL: node_access_iteration_forward_%zu\n", i);
      goto cleanup;
    }

    node = dlist_next(node);
  }

  success = node == NULL &&
            dlist_end(&list) == NULL &&
            list.head == old_head &&
            list.tail == old_tail &&
            dlist_int_values_equal(&list, expected_forward, count);

  if (!success) {
    fprintf(stderr, "FAIL: node_access_iteration_forward\n");
    goto cleanup;
  }

  success = false;

  old_head = list.head;
  old_tail = list.tail;

  node = dlist_rbegin(&list);

  for (size_t i = 0; i < count; i++) {
    size_t index = count - 1 - i;
    int value = 0;

    if (node == NULL ||
        dlist_node_get(&list, node, &value) != 0 ||
        value != expected_forward[index]) {
      fprintf(stderr, "FAIL: node_access_iteration_reverse_%zu\n", index);
      goto cleanup;
    }

    value += 1;

    if (dlist_node_set(&list, node, &value) != 0) {
      fprintf(stderr, "FAIL: node_access_iteration_reverse_%zu\n", index);
      goto cleanup;
    }

    node = dlist_prev(node);
  }

  success = node == NULL &&
            dlist_rend(&list) == NULL &&
            list.head == old_head &&
            list.tail == old_tail &&
            dlist_int_values_equal(&list, expected_reverse, count);

  if (!success) {
    fprintf(stderr, "FAIL: node_access_iteration_reverse\n");
    goto cleanup;
  }

  printf("PASS: node_access_iteration\n");

  success = true;

cleanup:
  dlist_destroy(&list);
  return success;
}

int main(void) {
  bool passed = true;
  passed &= test_dlist_init();
  passed &= test_dlist_destroy();

  passed &= test_dlist_size();
  passed &= test_dlist_is_empty();

  passed &= test_dlist_push_front();
  passed &= test_dlist_push_back();
  passed &= test_dlist_pop_front();
  passed &= test_dlist_pop_back();
  passed &= test_dlist_insert();
  passed &= test_dlist_erase();
  passed &= test_dlist_insert_before();
  passed &= test_dlist_insert_after();
  passed &= test_dlist_erase_node();
  passed &= test_dlist_clear();

  passed &= test_dlist_front();
  passed &= test_dlist_back();
  passed &= test_dlist_get();
  passed &= test_dlist_set();

  passed &= test_dlist_iteration();
  passed &= test_dlist_node_at();
  passed &= test_dlist_node_get();
  passed &= test_dlist_node_set();

  passed &= test_dlist_find();
  passed &= test_dlist_find_if();
  passed &= test_dlist_foreach();

  passed &= test_dlist_reverse();
  passed &= test_dlist_concat();

  passed &= test_dlist_forward_order();
  passed &= test_dlist_reverse_order();
  passed &= test_dlist_mixed_operation();

  passed &= test_dlist_unsigned_char();
  passed &= test_dlist_double();
  passed &= test_dlist_struct();
  passed &= test_dlist_pointer();

  passed &= test_dlist_node_access_iteration();

  if (!passed) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
