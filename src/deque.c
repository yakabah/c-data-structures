#include "deque.h"

#include "dlist.h"

#include <stdbool.h>
#include <stddef.h>

/* Lifecycle */
int deque_init(struct deque *deque, size_t element_size) {
  if (deque == NULL) {
    return -1;
  }

  return dlist_init(&deque->list, element_size);
}

void deque_destroy(struct deque *deque) {
  if (deque == NULL) {
    return;
  }

  dlist_destroy(&deque->list);
}

/* Queries */
size_t deque_size(const struct deque *deque) {
  if (deque == NULL) {
    return 0;
  }

  return dlist_size(&deque->list);
}

bool deque_is_empty(const struct deque *deque) {
  if (deque == NULL) {
    return true;
  }

  return dlist_is_empty(&deque->list);
}

/* Element access */
int deque_front(const struct deque *deque, void *out) {
  if (deque == NULL) {
    return -1;
  }

  return dlist_front(&deque->list, out);
}

int deque_back(const struct deque *deque, void *out) {
  if (deque == NULL) {
    return -1;
  }

  return dlist_back(&deque->list, out);
}

/* Modifiers */
int deque_push_front(struct deque *deque, const void *value) {
  if (deque == NULL) {
    return -1;
  }

  return dlist_push_front(&deque->list, value);
}

int deque_push_back(struct deque *deque, const void *value) {
  if (deque == NULL) {
    return -1;
  }

  return dlist_push_back(&deque->list, value);
}

int deque_pop_front(struct deque *deque, void *out) {
  if (deque == NULL) {
    return -1;
  }

  return dlist_pop_front(&deque->list, out);
}

int deque_pop_back(struct deque *deque, void *out) {
  if (deque == NULL) {
    return -1;
  }

  return dlist_pop_back(&deque->list, out);
}

void deque_clear(struct deque *deque) {
  if (deque == NULL) {
    return;
  }

  dlist_clear(&deque->list);
}
