/**
 * @file bitset.h
 * @brief Bitset interface.
 */

#ifndef BITSET_H
#define BITSET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief A fixed-length bitset.
 *
 * - Valid logical bit indices are in the range [0, nbits).
 * - The number of logical bits is fixed for the lifetime of the initialized
 *   bitset.
 * - All logical bits are initially zero.
 * - All unused bits in the last word are always zero.
 * - The bitset owns its allocated storage.
 * - Copying the bitset structure must not be used to create another owner.
 * - The caller is responsible for destroying the bitset after use.
 * - The caller must not access the members directly.
 * - The bitset does not provide internal synchronization. The caller must
 *   synchronize concurrent accesses when necessary.
 * - Unless otherwise specified, the caller must use an initialized bitset.
 * - Query functions also accept zero-initialized and previously destroyed
 *   bitsets. For these bitsets, size and count return zero, any and all
 *   return false, and none returns true.
 * - A non-NULL out argument must point to a valid, writable bool object
 *   that does not overlap any bitset structure or its allocated storage
 *   involved in the operation.
 * - Whole-bitset modifiers accept zero-initialized and previously destroyed
 *   bitsets and leave them unchanged.
 * - Set operations and set relations fail if the participating bitsets
 *   have different numbers of logical bits.
 * - Set operations allow the destination and either or both operands
 *   to refer to the same bitset.
 */
struct bitset {
  uint64_t *words;
  size_t nbits;
};

/* Lifecycle */
/**
 * @brief Initializes a bitset with the specified number of logical bits.
 *
 * @param set The bitset to initialize.
 * @param nbits The number of logical bits.
 *
 * @retval 0 Success.
 * @retval -1 If set is NULL, nbits is zero, or memory allocation fails.
 *
 * @pre If set is non-NULL, it must point to a valid, writable bitset object
 *      that does not already own allocated storage.
 *
 * @post On failure, the set is not modified if set is non-NULL.
 */
int bitset_init(struct bitset *set, size_t nbits);

/**
 * @brief Releases the allocated storage and resets all members to zero or NULL.
 *
 * @pre If set is non-NULL, it must point to an initialized, zero-initialized,
 *      or previously destroyed bitset.
 *
 * @note Passing NULL has no effect.
 * @note This function may be called repeatedly on the same bitset.
 * @note The bitset must be reinitialized before accessing or modifying its
 *       bits.
 */
void bitset_destroy(struct bitset *set);

/* Queries */
/**
 * @brief Returns the number of logical bits, or zero if set is NULL.
 */
size_t bitset_size(const struct bitset *set);

/**
 * @brief Returns the number of set bits, or zero if set is NULL.
 */
size_t bitset_count(const struct bitset *set);

/**
 * @brief Returns true if at least one bit is set, or false if set is
 *        NULL.
 */
bool bitset_any(const struct bitset *set);

/**
 * @brief Returns true if set is NULL or no bits are set.
 */
bool bitset_none(const struct bitset *set);

/**
 * @brief Returns true if all logical bits are set, or false if set is NULL.
 */
bool bitset_all(const struct bitset *set);

/* Element access */
/**
 * @brief Checks whether the specified bit is set.
 *
 * @param set The bitset to access.
 * @param index The logical bit index.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If set is NULL, out is NULL, or index is out of range.
 *
 * @post On success, *out is true if the specified bit is set, and false
 *       otherwise.
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int bitset_test(const struct bitset *set, size_t index, bool *out);

/* Single-bit modifiers */
/**
 * @brief Sets the specified bit.
 *
 * @param set The bitset to modify.
 * @param index The logical bit index.
 *
 * @retval 0 Success.
 * @retval -1 If set is NULL or index is out of range.
 *
 * @post On success, all other bits remain unchanged.
 * @post On failure, the bitset remains unchanged if set is non-NULL.
 */
int bitset_set(struct bitset *set, size_t index);

/**
 * @brief Resets the specified bit.
 *
 * @param set The bitset to modify.
 * @param index The logical bit index.
 *
 * @retval 0 Success.
 * @retval -1 If set is NULL or index is out of range.
 *
 * @post On success, all other bits remain unchanged.
 * @post On failure, the bitset remains unchanged if set is non-NULL.
 */
int bitset_reset(struct bitset *set, size_t index);

/**
 * @brief Flips the specified bit.
 *
 * @param set The bitset to modify.
 * @param index The logical bit index.
 *
 * @retval 0 Success.
 * @retval -1 If set is NULL or index is out of range.
 *
 * @post On success, all other bits remain unchanged.
 * @post On failure, the bitset remains unchanged if set is non-NULL.
 */
int bitset_flip(struct bitset *set, size_t index);

/* Whole-bitset modifiers */
/**
 * @brief Sets all logical bits.
 *
 * @param set The bitset to modify.
 *
 * @note Passing NULL has no effect.
 */
void bitset_set_all(struct bitset *set);

/**
 * @brief Resets all logical bits.
 *
 * @param set The bitset to modify.
 *
 * @note Passing NULL has no effect.
 */
void bitset_reset_all(struct bitset *set);

/**
 * @brief Flips all logical bits.
 *
 * @param set The bitset to modify.
 *
 * @note Passing NULL has no effect.
 */
void bitset_flip_all(struct bitset *set);

/* Set operations */
/**
 * @brief Stores the union of a and b in dst.
 *
 * @param dst The destination bitset.
 * @param a The first operand.
 * @param b The second operand.
 *
 * @retval 0 Success.
 * @retval -1 If any argument is NULL or the bitset sizes differ.
 *
 * @post On failure, the destination bitset remains unchanged if dst is
 *       non-NULL.
 */
int bitset_union(struct bitset *dst, const struct bitset *a,
                 const struct bitset *b);

/**
 * @brief Stores the intersection of a and b in dst.
 *
 * @param dst The destination bitset.
 * @param a The first operand.
 * @param b The second operand.
 *
 * @retval 0 Success.
 * @retval -1 If any argument is NULL or the bitset sizes differ.
 *
 * @post On failure, the destination bitset remains unchanged if dst is
 *       non-NULL.
 */
int bitset_intersection(struct bitset *dst, const struct bitset *a,
                        const struct bitset *b);

/**
 * @brief Stores the set of elements in a but not in b in dst.
 *
 * @param dst The destination bitset.
 * @param a The first operand.
 * @param b The second operand.
 *
 * @retval 0 Success.
 * @retval -1 If any argument is NULL or the bitset sizes differ.
 *
 * @post On failure, the destination bitset remains unchanged if dst is
 *       non-NULL.
 */
int bitset_difference(struct bitset *dst, const struct bitset *a,
                      const struct bitset *b);

/**
 * @brief Stores the symmetric difference of a and b in dst.
 *
 * @param dst The destination bitset.
 * @param a The first operand.
 * @param b The second operand.
 *
 * @retval 0 Success.
 * @retval -1 If any argument is NULL or the bitset sizes differ.
 *
 * @post On failure, the destination bitset remains unchanged if dst is
 *       non-NULL.
 */
int bitset_symmetric_difference(struct bitset *dst, const struct bitset *a,
                                const struct bitset *b);

/* Set relations */
/**
 * @brief Checks whether a and b are equal.
 *
 * @param a The first operand.
 * @param b The second operand.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If any argument is NULL or the bitset sizes differ.
 *
 * @post On success, *out is true if a and b are equal, and false otherwise.
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int bitset_equals(const struct bitset *a, const struct bitset *b, bool *out);

/**
 * @brief Checks whether a is a subset of b.
 *
 * @param a The first operand.
 * @param b The second operand.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If any argument is NULL or the bitset sizes differ.
 *
 * @post On success, *out is true if a is a subset of b, and false otherwise.
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int bitset_is_subset(const struct bitset *a, const struct bitset *b, bool *out);

/**
 * @brief Checks whether a is a superset of b.
 *
 * @param a The first operand.
 * @param b The second operand.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If any argument is NULL or the bitset sizes differ.
 *
 * @post On success, *out is true if a is a superset of b, and false
 *       otherwise.
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int bitset_is_superset(const struct bitset *a, const struct bitset *b,
                       bool *out);

/**
 * @brief Checks whether a and b are disjoint.
 *
 * @param a The first operand.
 * @param b The second operand.
 * @param out A pointer to the destination object.
 *
 * @retval 0 Success.
 * @retval -1 If any argument is NULL or the bitset sizes differ.
 *
 * @post On success, *out is true if a and b are disjoint, and false
 *       otherwise.
 * @post On failure, the output object remains unchanged if out is non-NULL.
 */
int bitset_is_disjoint(const struct bitset *a, const struct bitset *b,
                       bool *out);

#endif
