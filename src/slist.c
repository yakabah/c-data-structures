#include "slist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

struct slist_node {
  int value;
  struct slist_node *next;
};

/* Internal helpers */
static struct slist_node *find_node_at(const struct slist *list, size_t index) {
  if (list == NULL || index >= list->size) {
    return NULL;
  }

  struct slist_node *current = list->head;
  for (size_t i = 0; i < index; i++) {
    current = current->next;
  }

  return current;
}

/* Lifecycle */
int slist_init(struct slist *list) {
  if (list == NULL) {
    return -1;
  }

  *list = (struct slist){0};

  return 0;
}

void slist_destroy(struct slist *list) { slist_clear(list); }

/* State */
size_t slist_size(const struct slist *list) {
  if (list == NULL) {
    return 0;
  }

  return list->size;
}

bool slist_is_empty(const struct slist *list) {
  return list == NULL || list->size == 0;
}

/* Modifiers */
int slist_push_front(struct slist *list, int value) {
  if (list == NULL || list->size == SIZE_MAX) {
    return -1;
  }

  struct slist_node *node = malloc(sizeof(*node));
  if (node == NULL) {
    return -1;
  }

  *node = (struct slist_node){
      .value = value,
      .next = list->head,
  };

  if (list->size == 0) {
    list->tail = node;
  }

  list->head = node;
  list->size++;

  return 0;
}

int slist_push_back(struct slist *list, int value) {
  if (list == NULL || list->size == SIZE_MAX) {
    return -1;
  }

  struct slist_node *node = malloc(sizeof(*node));
  if (node == NULL) {
    return -1;
  }

  *node = (struct slist_node){
      .value = value,
      .next = NULL,
  };

  if (list->size == 0) {
    list->head = node;
  } else {
    list->tail->next = node;
  }

  list->tail = node;
  list->size++;

  return 0;
}

int slist_pop_front(struct slist *list, int *out) {
  if (slist_is_empty(list) || out == NULL) {
    return -1;
  }

  struct slist_node *old_head = list->head;
  *out = old_head->value;
  list->head = old_head->next;
  list->size--;

  if (list->head == NULL) {
    list->tail = NULL;
  }

  free(old_head);

  return 0;
}

int slist_pop_back(struct slist *list, int *out) {
  if (out == NULL || slist_is_empty(list)) {
    return -1;
  }

  size_t index = list->size - 1;

  return slist_erase(list, index, out);
}

int slist_insert(struct slist *list, size_t index, int value) {
  if (list == NULL || index > list->size || list->size == SIZE_MAX) {
    return -1;
  }

  if (index == 0) {
    return slist_push_front(list, value);
  }

  if (index == list->size) {
    return slist_push_back(list, value);
  }

  struct slist_node *prev = find_node_at(list, index - 1);
  struct slist_node *node = malloc(sizeof(*node));

  if (node == NULL) {
    return -1;
  }

  *node = (struct slist_node){
      .value = value,
      .next = prev->next,
  };
  prev->next = node;
  list->size++;

  return 0;
}

int slist_erase(struct slist *list, size_t index, int *out) {
  if (list == NULL || out == NULL || index >= list->size) {
    return -1;
  }

  if (index == 0) {
    return slist_pop_front(list, out);
  }

  struct slist_node *prev = find_node_at(list, index - 1);
  struct slist_node *node = prev->next;

  *out = node->value;
  prev->next = node->next;

  if (node == list->tail) {
    list->tail = prev;
  }

  free(node);
  list->size--;

  return 0;
}

int slist_insert_after(struct slist *list, struct slist_node *node, int value) {
  if (list == NULL || node == NULL || list->size == SIZE_MAX) {
    return -1;
  }

  struct slist_node *new_node = malloc(sizeof(*new_node));
  if (new_node == NULL) {
    return -1;
  }

  *new_node = (struct slist_node){
      .value = value,
      .next = node->next,
  };

  node->next = new_node;

  if (node == list->tail) {
    list->tail = new_node;
  }

  list->size++;

  return 0;
}

int slist_erase_after(struct slist *list, struct slist_node *node, int *out) {
  if (list == NULL || node == NULL || out == NULL || node->next == NULL) {
    return -1;
  }

  struct slist_node *target = node->next;

  *out = target->value;
  node->next = target->next;

  if (target == list->tail) {
    list->tail = node;
  }

  free(target);
  list->size--;

  return 0;
}

void slist_clear(struct slist *list) {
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

/* Element access */
int slist_front(const struct slist *list, int *out) {
  if (slist_is_empty(list) || out == NULL) {
    return -1;
  }

  *out = list->head->value;

  return 0;
}

int slist_back(const struct slist *list, int *out) {
  if (slist_is_empty(list) || out == NULL) {
    return -1;
  }

  *out = list->tail->value;

  return 0;
}

int slist_get(const struct slist *list, size_t index, int *out) {
  if (out == NULL) {
    return -1;
  }

  const struct slist_node *node = find_node_at(list, index);

  if (node == NULL) {
    return -1;
  }

  *out = node->value;

  return 0;
}

int slist_set(struct slist *list, size_t index, int value) {
  struct slist_node *node = find_node_at(list, index);

  if (node == NULL) {
    return -1;
  }

  node->value = value;

  return 0;
}

/* Traversal and node access */
struct slist_node *slist_begin(struct slist *list) {
  return list == NULL ? NULL : list->head;
}

struct slist_node *slist_end(const struct slist *list) {
  (void)list;
  return NULL;
}

struct slist_node *slist_next(struct slist_node *node) {
  return node == NULL ? NULL : node->next;
}

struct slist_node *slist_node_at(struct slist *list, size_t index) {
  return find_node_at(list, index);
}

int slist_node_get(const struct slist_node *node, int *out) {
  if (node == NULL || out == NULL) {
    return -1;
  }

  *out = node->value;

  return 0;
}

int slist_node_set(struct slist_node *node, int value) {
  if (node == NULL) {
    return -1;
  }

  node->value = value;

  return 0;
}

/* Search and callback-based traversal */
struct slist_node *slist_find(struct slist *list, int value) {
  if (slist_is_empty(list)) {
    return NULL;
  }

  for (struct slist_node *current = list->head; current != NULL;
       current = current->next) {
    if (current->value == value) {
      return current;
    }
  }

  return NULL;
}

int slist_foreach(const struct slist *list, slist_visit_fn visit, void *ctx) {
  if (list == NULL || visit == NULL) {
    return -1;
  }

  for (const struct slist_node *current = list->head; current != NULL;
       current = current->next) {
    visit(current->value, ctx);
  }

  return 0;
}

/* List operations */
int slist_reverse(struct slist *list) {
  if (list == NULL) {
    return -1;
  }

  struct slist_node *prev = NULL;
  struct slist_node *current = list->head;

  while (current != NULL) {
    struct slist_node *next = current->next;
    current->next = prev;
    prev = current;
    current = next;
  }

  list->tail = list->head;
  list->head = prev;

  return 0;
}

int slist_concat(struct slist *dst, struct slist *src) {
  if (dst == NULL ||
      src == NULL ||
      dst == src ||
      src->size > SIZE_MAX - dst->size) {
    return -1;
  }

  if (slist_is_empty(src)) {
    return 0;
  }

  if (slist_is_empty(dst)) {
    *dst = *src;
  } else {
    dst->tail->next = src->head;
    dst->tail = src->tail;
    dst->size += src->size;
  }

  *src = (struct slist){0};

  return 0;
}
