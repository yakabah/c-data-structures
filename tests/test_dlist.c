#include "dlist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Internal helpers */
static bool dlist_is_in_empty_state(const struct dlist *list,
                                    size_t expected_element_size) {
  return list != NULL &&
         list->head == NULL &&
         list->tail == NULL &&
         list->size == 0 &&
         list->element_size == expected_element_size;
}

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

int main(void) {
  bool passed = true;
  passed &= test_dlist_init();
  passed &= test_dlist_size();
  passed &= test_dlist_is_empty();

  if (!passed) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
