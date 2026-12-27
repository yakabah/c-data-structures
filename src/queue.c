#include "queue.h"

#include "slist.h"

#include <stdbool.h>
#include <stddef.h>

/* Lifecycle */
int queue_init(struct queue *queue, size_t element_size) {
  if (queue == NULL) {
    return -1;
  }

  return slist_init(&queue->list, element_size);
}

void queue_destroy(struct queue *queue) {
  if (queue == NULL) {
    return;
  }

  slist_destroy(&queue->list);
}

/* Queries */
size_t queue_size(const struct queue *queue) {
  if (queue == NULL) {
    return 0;
  }

  return slist_size(&queue->list);
}

bool queue_is_empty(const struct queue *queue) {
  if (queue == NULL) {
    return true;
  }

  return slist_is_empty(&queue->list);
}

/* Element access */
int queue_peek(const struct queue *queue, void *out) {
  if (queue == NULL) {
    return -1;
  }

  return slist_front(&queue->list, out);
}

/* Modifiers */
int queue_enqueue(struct queue *queue, const void *value) {
  if (queue == NULL) {
    return -1;
  }

  return slist_push_back(&queue->list, value);
}

int queue_dequeue(struct queue *queue, void *out) {
  if (queue == NULL) {
    return -1;
  }

  return slist_pop_front(&queue->list, out);
}

void queue_clear(struct queue *queue) {
  if (queue == NULL) {
    return;
  }

  slist_clear(&queue->list);
}
