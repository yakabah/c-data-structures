#include "bitset.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define BITS_PER_WORD 64

/* Internal helpers */
static size_t word_count(size_t nbits) {
  return nbits / BITS_PER_WORD + (nbits % BITS_PER_WORD != 0);
}

/* Lifecycle */
int bitset_init(struct bitset *set, size_t nbits) {
  if (set == NULL || nbits == 0) {
    return -1;
  }

  size_t count = word_count(nbits);
  uint64_t *words = calloc(count, sizeof(*words));

  if (words == NULL) {
    return -1;
  }

  *set = (struct bitset){
      .words = words,
      .nbits = nbits,
  };

  return 0;
}

void bitset_destroy(struct bitset *set) {
  if (set == NULL) {
    return;
  }

  free(set->words);
  *set = (struct bitset){0};
}

/* Queries */

/* Element access */

/* Single-bit modifiers */

/* Whole-bitset modifiers */

/* Set operations */

/* Set relations */
