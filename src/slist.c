#include "slist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

struct slist_node {
  int value;
  struct slist_node *next;
};

int slist_init(struct slist *list) {
  if (list == NULL) {
    return -1;
  }

  *list = (struct slist){0};

  return 0;
}

void slist_destroy(struct slist *list) {
  if (list == NULL) {
    return;
  }

  struct slist_node *current = list->head;

  while (current != NULL) {
    struct slist_node *next = current->next;
    free(current);
    current = next;
  }

  *list = (struct slist){0};
}

size_t slist_size(const struct slist *list) {
  if (list == NULL) {
    return 0;
  }

  return list->size;
}

bool slist_is_empty(const struct slist *list) {
  return list == NULL || list->size == 0;
}
