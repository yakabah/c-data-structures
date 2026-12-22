#include "dlist.h"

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
