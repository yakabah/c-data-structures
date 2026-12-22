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

/* Lifecycle */

/* State */

/* Modifiers */
