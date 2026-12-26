#include "dlist.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct dlist_node {
  struct dlist_node *prev;
  struct dlist_node *next;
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

static struct dlist_node *node_create(size_t element_size, const void *value) {
  if (value == NULL || element_size == 0) {
    return NULL;
  }

  size_t allocated_size;
  if (checked_add_size(sizeof(struct dlist_node), element_size,
                       &allocated_size) != 0) {
    return NULL;
  }

  struct dlist_node *node = malloc(allocated_size);

  if (node == NULL) {
    return NULL;
  }

  node->prev = NULL;
  node->next = NULL;
  memcpy(node->data, value, element_size);

  return node;
}

static void node_destroy(struct dlist_node *node) { free(node); }

static void link_between(struct dlist *list, struct dlist_node *prev,
                         struct dlist_node *next, struct dlist_node *node) {
  assert(list != NULL);
  assert(node != NULL);
  assert(list->size < SIZE_MAX);

  node->prev = prev;
  node->next = next;

  if (prev != NULL) {
    prev->next = node;
  } else {
    list->head = node;
  }

  if (next != NULL) {
    next->prev = node;
  } else {
    list->tail = node;
  }

  list->size++;
}

static void unlink_node(struct dlist *list, struct dlist_node *node) {
  assert(list != NULL);
  assert(node != NULL);
  assert(list->size > 0);

  struct dlist_node *prev = node->prev;
  struct dlist_node *next = node->next;

  if (prev != NULL) {
    prev->next = next;
  } else {
    list->head = next;
  }

  if (next != NULL) {
    next->prev = prev;
  } else {
    list->tail = prev;
  }

  list->size--;

  node->prev = NULL;
  node->next = NULL;
}

static struct dlist_node *find_node_at(const struct dlist *list, size_t index) {
  if (list == NULL || index >= list->size) {
    return NULL;
  }

  if (index < list->size / 2) {
    struct dlist_node *current = list->head;

    for (size_t i = 0; i < index; i++) {
      current = current->next;
    }

    return current;
  } else {
    struct dlist_node *current = list->tail;

    for (size_t i = list->size - 1; i > index; i--) {
      current = current->prev;
    }

    return current;
  }
}

/* Lifecycle */
int dlist_init(struct dlist *list, size_t element_size) {
  if (list == NULL ||
      element_size == 0 ||
      element_size > SIZE_MAX - sizeof(struct dlist_node)) {
    return -1;
  }

  *list = (struct dlist){
      .element_size = element_size,
  };

  return 0;
}

void dlist_destroy(struct dlist *list) {
  if (list == NULL) {
    return;
  }

  if (list->element_size != 0) {
    dlist_clear(list);
  }

  *list = (struct dlist){0};
}

/* State */
size_t dlist_size(const struct dlist *list) {
  if (list == NULL) {
    return 0;
  }

  return list->size;
}

bool dlist_is_empty(const struct dlist *list) {
  return list == NULL || list->size == 0;
}

/* Modifiers */
int dlist_push_front(struct dlist *list, const void *value) {
  if (list == NULL ||
      value == NULL ||
      list->element_size == 0 ||
      list->size == SIZE_MAX) {
    return -1;
  }

  struct dlist_node *node = node_create(list->element_size, value);

  if (node == NULL) {
    return -1;
  }

  link_between(list, NULL, list->head, node);

  return 0;
}

int dlist_push_back(struct dlist *list, const void *value) {
  if (list == NULL ||
      value == NULL ||
      list->element_size == 0 ||
      list->size == SIZE_MAX) {
    return -1;
  }

  struct dlist_node *node = node_create(list->element_size, value);

  if (node == NULL) {
    return -1;
  }

  link_between(list, list->tail, NULL, node);

  return 0;
}

int dlist_pop_front(struct dlist *list, void *out) {
  if (dlist_is_empty(list)) {
    return -1;
  }

  struct dlist_node *node = list->head;

  if (out != NULL) {
    memcpy(out, node->data, list->element_size);
  }

  unlink_node(list, node);

  node_destroy(node);

  return 0;
}

int dlist_pop_back(struct dlist *list, void *out) {
  if (dlist_is_empty(list)) {
    return -1;
  }

  struct dlist_node *node = list->tail;

  if (out != NULL) {
    memcpy(out, node->data, list->element_size);
  }

  unlink_node(list, node);

  node_destroy(node);

  return 0;
}

int dlist_insert(struct dlist *list, size_t index, const void *value) {
  if (list == NULL ||
      value == NULL ||
      list->element_size == 0 ||
      list->size == SIZE_MAX ||
      index > list->size) {
    return -1;
  }

  struct dlist_node *prev = NULL;
  struct dlist_node *next = NULL;

  if (index == list->size) {
    prev = list->tail;
  } else {
    next = find_node_at(list, index);
    prev = next->prev;
  }

  struct dlist_node *node = node_create(list->element_size, value);

  if (node == NULL) {
    return -1;
  }

  link_between(list, prev, next, node);

  return 0;
}

int dlist_erase(struct dlist *list, size_t index, void *out) {
  struct dlist_node *node = find_node_at(list, index);

  if (node == NULL) {
    return -1;
  }

  if (out != NULL) {
    memcpy(out, node->data, list->element_size);
  }

  unlink_node(list, node);
  node_destroy(node);

  return 0;
}

int dlist_insert_before(struct dlist *list, struct dlist_node *node,
                        const void *value) {
  if (list == NULL || node == NULL || value == NULL || list->size == SIZE_MAX) {
    return -1;
  }

  struct dlist_node *new_node = node_create(list->element_size, value);

  if (new_node == NULL) {
    return -1;
  }

  link_between(list, node->prev, node, new_node);

  return 0;
}

int dlist_insert_after(struct dlist *list, struct dlist_node *node,
                       const void *value) {
  if (list == NULL || node == NULL || value == NULL || list->size == SIZE_MAX) {
    return -1;
  }

  struct dlist_node *new_node = node_create(list->element_size, value);

  if (new_node == NULL) {
    return -1;
  }

  link_between(list, node, node->next, new_node);

  return 0;
}

int dlist_erase_node(struct dlist *list, struct dlist_node *node, void *out) {
  if (list == NULL || node == NULL) {
    return -1;
  }

  if (out != NULL) {
    memcpy(out, node->data, list->element_size);
  }

  unlink_node(list, node);
  node_destroy(node);

  return 0;
}

void dlist_clear(struct dlist *list) {
  if (list == NULL) {
    return;
  }

  while (list->head != NULL) {
    struct dlist_node *node = list->head;
    unlink_node(list, node);
    node_destroy(node);
  }
}

/* Element Access */
int dlist_front(const struct dlist *list, void *out) {
  if (out == NULL || dlist_is_empty(list)) {
    return -1;
  }

  memcpy(out, list->head->data, list->element_size);

  return 0;
}

int dlist_back(const struct dlist *list, void *out) {
  if (out == NULL || dlist_is_empty(list)) {
    return -1;
  }

  memcpy(out, list->tail->data, list->element_size);

  return 0;
}

int dlist_get(const struct dlist *list, size_t index, void *out) {
  if (out == NULL) {
    return -1;
  }

  const struct dlist_node *node = find_node_at(list, index);

  if (node == NULL) {
    return -1;
  }

  memcpy(out, node->data, list->element_size);

  return 0;
}

int dlist_set(struct dlist *list, size_t index, const void *value) {
  if (value == NULL) {
    return -1;
  }

  struct dlist_node *node = find_node_at(list, index);

  if (node == NULL) {
    return -1;
  }

  memcpy(node->data, value, list->element_size);

  return 0;
}

/* Iteration */
struct dlist_node *dlist_begin(const struct dlist *list) {
  return list == NULL ? NULL : list->head;
}

struct dlist_node *dlist_end(const struct dlist *list) {
  (void)list;
  return NULL;
}

struct dlist_node *dlist_next(const struct dlist_node *node) {
  return node == NULL ? NULL : node->next;
}

struct dlist_node *dlist_rbegin(const struct dlist *list) {
  return list == NULL ? NULL : list->tail;
}

struct dlist_node *dlist_rend(const struct dlist *list) {
  (void)list;
  return NULL;
}

struct dlist_node *dlist_prev(const struct dlist_node *node) {
  return node == NULL ? NULL : node->prev;
}

/* Node Access */
struct dlist_node *dlist_node_at(const struct dlist *list, size_t index) {
  return find_node_at(list, index);
}

int dlist_node_get(const struct dlist *list, const struct dlist_node *node,
                   void *out) {
  if (list == NULL || node == NULL || out == NULL) {
    return -1;
  }

  memcpy(out, node->data, list->element_size);

  return 0;
}

int dlist_node_set(struct dlist *list, struct dlist_node *node,
                   const void *value) {
  if (list == NULL || node == NULL || value == NULL) {
    return -1;
  }

  memcpy(node->data, value, list->element_size);

  return 0;
}

/* Search and callback-based traversal */
struct dlist_node *dlist_find(const struct dlist *list, const void *value,
                              dlist_equal_fn equal) {
  if (list == NULL || value == NULL || equal == NULL) {
    return NULL;
  }

  for (struct dlist_node *current = list->head; current != NULL;
       current = current->next) {
    if (equal(current->data, value)) {
      return current;
    }
  }

  return NULL;
}

struct dlist_node *dlist_find_if(const struct dlist *list,
                                 dlist_predicate_fn predicate, void *context) {
  if (list == NULL || predicate == NULL) {
    return NULL;
  }

  for (struct dlist_node *current = list->head; current != NULL;
       current = current->next) {
    if (predicate(current->data, context)) {
      return current;
    }
  }

  return NULL;
}

int dlist_foreach(const struct dlist *list, dlist_visit_fn visit,
                  void *context) {
  if (list == NULL || visit == NULL) {
    return -1;
  }

  for (const struct dlist_node *current = list->head; current != NULL;
       current = current->next) {
    visit(current->data, context);
  }

  return 0;
}

/* List operations */
int dlist_reverse(struct dlist *list) {
  if (list == NULL || list->element_size == 0) {
    return -1;
  }

  struct dlist_node *current = list->head;

  while (current != NULL) {
    struct dlist_node *next = current->next;

    current->next = current->prev;
    current->prev = next;

    current = next;
  }

  struct dlist_node *tmp = list->head;
  list->head = list->tail;
  list->tail = tmp;

  return 0;
}

int dlist_concat(struct dlist *dst, struct dlist *src) {
  if (dst == NULL ||
      src == NULL ||
      dst == src ||
      dst->element_size == 0 ||
      src->element_size == 0 ||
      dst->element_size != src->element_size ||
      src->size > SIZE_MAX - dst->size) {
    return -1;
  }

  if (dlist_is_empty(src)) {
    return 0;
  }

  if (dlist_is_empty(dst)) {
    *dst = *src;
  } else {
    dst->tail->next = src->head;
    src->head->prev = dst->tail;
    dst->tail = src->tail;
    dst->size += src->size;
  }

  *src = (struct dlist){
      .element_size = src->element_size,
  };

  return 0;
}
