#ifndef SLIST_H
#define SLIST_H

#include <stdbool.h>
#include <stddef.h>

struct slist_node;

struct slist {
  struct slist_node *head;
  struct slist_node *tail;
  size_t size;
};

/* Lifecycle */
int slist_init(struct slist *list);
void slist_destroy(struct slist *list);

/* State */
size_t slist_size(const struct slist *list);
bool slist_is_empty(const struct slist *list);

/* Modifiers */
int slist_push_front(struct slist *list, int value);
int slist_push_back(struct slist *list, int value);
int slist_pop_front(struct slist *list, int *out);
void slist_clear(struct slist *list);

/* Element access */
int slist_front(const struct slist *list, int *out);
int slist_back(const struct slist *list, int *out);

#endif
