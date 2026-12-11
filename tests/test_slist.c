#include "slist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static bool slist_is_in_empty_state(const struct slist *list) {
  return list->head == NULL && list->tail == NULL && list->size == 0;
}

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

  slist_destroy(NULL);
  printf("PASS: destroy_null\n");

  return all_passed;
}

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

int main(void) {
  bool passed = test_slist_init();
  passed &= test_slist_destroy();
  passed &= test_slist_size();
  passed &= test_slist_is_empty();

  if (!passed) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
