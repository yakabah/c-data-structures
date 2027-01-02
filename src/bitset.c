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

static size_t word_index(size_t index) { return index / BITS_PER_WORD; }

static uint64_t bit_mask(size_t index) {
  return UINT64_C(1) << (index % BITS_PER_WORD);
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
int bitset_test(const struct bitset *set, size_t index, bool *out) {
  if (set == NULL || out == NULL || index >= set->nbits) {
    return -1;
  }

  size_t word_idx = word_index(index);
  uint64_t mask = bit_mask(index);

  *out = (set->words[word_idx] & mask) != 0;

  return 0;
}

/* Single-bit modifiers */
int bitset_set(struct bitset *set, size_t index) {
  if (set == NULL || index >= set->nbits) {
    return -1;
  }

  size_t word_idx = word_index(index);
  uint64_t mask = bit_mask(index);

  set->words[word_idx] |= mask;

  return 0;
}

int bitset_reset(struct bitset *set, size_t index) {
  if (set == NULL || index >= set->nbits) {
    return -1;
  }

  size_t word_idx = word_index(index);
  uint64_t mask = bit_mask(index);

  set->words[word_idx] &= ~mask;

  return 0;
}

int bitset_flip(struct bitset *set, size_t index) {
  if (set == NULL || index >= set->nbits) {
    return -1;
  }

  size_t word_idx = word_index(index);
  uint64_t mask = bit_mask(index);

  set->words[word_idx] ^= mask;

  return 0;
}

/* Whole-bitset modifiers */

/* Set operations */

/* Set relations */
