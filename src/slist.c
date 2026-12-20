#include "slist.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct slist_node {
  struct slist_node *next;
  size_t element_size;
  unsigned char data[];
};

/* Internal helpers */
static int checked_add_size(size_t a, size_t b, size_t *out) {
  if (out == NULL || a > SIZE_MAX - b) {
    return -1;
  }

  *out = a + b;

  return 0;
}

static struct slist_node *node_create(size_t element_size, const void *value) {
  if (value == NULL || element_size == 0) {
    return NULL;
  }

  size_t allocated_size;
  if (checked_add_size(sizeof(struct slist_node), element_size,
                       &allocated_size) != 0) {
    return NULL;
  }

  struct slist_node *node = malloc(allocated_size);

  if (node == NULL) {
    return NULL;
  }

  node->next = NULL;
  node->element_size = element_size;
  memcpy(node->data, value, element_size);

  return node;
}

static void node_destroy(struct slist_node *node) { free(node); }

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
int slist_init(struct slist *list, size_t element_size) {
  if (list == NULL ||
      element_size == 0 ||
      element_size > SIZE_MAX - sizeof(struct slist_node)) {
    return -1;
  }

  *list = (struct slist){
      .element_size = element_size,
  };

  return 0;
}

void slist_destroy(struct slist *list) {
  if (list == NULL) {
    return;
  }

  slist_clear(list);
  *list = (struct slist){0};
}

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
int slist_push_front(struct slist *list, const void *value) {
  if (list == NULL || value == NULL || list->size == SIZE_MAX) {
    return -1;
  }

  struct slist_node *node = node_create(list->element_size, value);

  if (node == NULL) {
    return -1;
  }

  node->next = list->head;

  if (list->size == 0) {
    list->tail = node;
  }

  list->head = node;
  list->size++;

  return 0;
}

int slist_push_back(struct slist *list, const void *value) {
  if (list == NULL || value == NULL || list->size == SIZE_MAX) {
    return -1;
  }

  struct slist_node *node = node_create(list->element_size, value);

  if (node == NULL) {
    return -1;
  }

  if (list->size == 0) {
    list->head = node;
  } else {
    list->tail->next = node;
  }

  list->tail = node;
  list->size++;

  return 0;
}

int slist_pop_front(struct slist *list, void *out) {
  if (slist_is_empty(list)) {
    return -1;
  }

  struct slist_node *old_head = list->head;

  if (out != NULL) {
    memcpy(out, old_head->data, list->element_size);
  }

  list->head = old_head->next;
  list->size--;

  if (list->head == NULL) {
    list->tail = NULL;
  }

  node_destroy(old_head);

  return 0;
}

int slist_pop_back(struct slist *list, void *out) {
  if (slist_is_empty(list)) {
    return -1;
  }

  size_t index = list->size - 1;

  return slist_erase(list, index, out);
}

int slist_insert(struct slist *list, size_t index, const void *value) {
  if (list == NULL ||
      value == NULL ||
      index > list->size ||
      list->size == SIZE_MAX) {
    return -1;
  }

  if (index == 0) {
    return slist_push_front(list, value);
  }

  if (index == list->size) {
    return slist_push_back(list, value);
  }

  struct slist_node *prev = find_node_at(list, index - 1);

  return slist_insert_after(list, prev, value);
}

int slist_erase(struct slist *list, size_t index, void *out) {
  if (list == NULL || index >= list->size) {
    return -1;
  }

  if (index == 0) {
    return slist_pop_front(list, out);
  }

  struct slist_node *prev = find_node_at(list, index - 1);

  return slist_erase_after(list, prev, out);
}

int slist_insert_after(struct slist *list, struct slist_node *node,
                       const void *value) {
  if (list == NULL || node == NULL || value == NULL || list->size == SIZE_MAX) {
    return -1;
  }

  struct slist_node *new_node = node_create(list->element_size, value);

  if (new_node == NULL) {
    return -1;
  }

  new_node->next = node->next;

  node->next = new_node;

  if (node == list->tail) {
    list->tail = new_node;
  }

  list->size++;

  return 0;
}

int slist_erase_after(struct slist *list, struct slist_node *node, void *out) {
  if (list == NULL || node == NULL || node->next == NULL) {
    return -1;
  }

  struct slist_node *target = node->next;

  if (out != NULL) {
    memcpy(out, target->data, list->element_size);
  }

  node->next = target->next;

  if (target == list->tail) {
    list->tail = node;
  }

  node_destroy(target);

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
    node_destroy(current);
    current = next;
  }

  *list = (struct slist){
      .element_size = list->element_size,
  };
}

/* Element access */
int slist_front(const struct slist *list, void *out) {
  if (out == NULL || slist_is_empty(list)) {
    return -1;
  }

  return slist_node_get(list->head, out);
}

int slist_back(const struct slist *list, void *out) {
  if (out == NULL || slist_is_empty(list)) {
    return -1;
  }

  return slist_node_get(list->tail, out);
}

int slist_get(const struct slist *list, size_t index, void *out) {
  if (out == NULL) {
    return -1;
  }

  const struct slist_node *node = find_node_at(list, index);

  return slist_node_get(node, out);
}

int slist_set(struct slist *list, size_t index, const void *value) {
  if (value == NULL) {
    return -1;
  }

  struct slist_node *node = find_node_at(list, index);

  return slist_node_set(node, value);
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

int slist_node_get(const struct slist_node *node, void *out) {
  if (node == NULL || out == NULL) {
    return -1;
  }

  memcpy(out, node->data, node->element_size);

  return 0;
}

int slist_node_set(struct slist_node *node, const void *value) {
  if (node == NULL || value == NULL) {
    return -1;
  }

  memcpy(node->data, value, node->element_size);

  return 0;
}

/* Search and callback-based traversal */
struct slist_node *slist_find(struct slist *list, const void *value,
                              slist_equal_fn equal) {
  if (list == NULL || value == NULL || equal == NULL) {
    return NULL;
  }

  for (struct slist_node *current = list->head; current != NULL;
       current = current->next) {
    if (equal(current->data, value)) {
      return current;
    }
  }

  return NULL;
}

struct slist_node *slist_find_if(struct slist *list,
                                 slist_predicate_fn predicate, void *context) {
  if (list == NULL || predicate == NULL) {
    return NULL;
  }

  for (struct slist_node *current = list->head; current != NULL;
       current = current->next) {
    if (predicate(current->data, context)) {
      return current;
    }
  }

  return NULL;
}

int slist_foreach(const struct slist *list, slist_visit_fn visit,
                  void *context) {
  if (list == NULL || visit == NULL) {
    return -1;
  }

  for (const struct slist_node *current = list->head; current != NULL;
       current = current->next) {
    visit(current->data, context);
  }

  return 0;
}

/* List operations */
int slist_reverse(struct slist *list) {
  if (list == NULL || list->element_size == 0) {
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
      dst->element_size == 0 ||
      src->element_size == 0 ||
      dst->element_size != src->element_size ||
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

  *src = (struct slist){
      .element_size = src->element_size,
  };

  return 0;
}
