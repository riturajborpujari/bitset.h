#ifndef __BITSET_H__
#define __BITSET_H__

#include <stdint.h>
#include <stdlib.h>

#define BITSET_CELL_SIZE_BYTES 8

typedef struct {
	uint64_t *val;
	size_t ncells;
} Bitset;

int BitsetSize(Bitset *set, size_t ncells);
int BitsetFree(Bitset *s);
int BitsetSet(Bitset *set, size_t n);
int BitsetReset(Bitset *set, size_t n);
int BitsetIsSet(Bitset *set, size_t n);

#ifdef BITSET_IMPLEMENTATION

int BitsetSize(Bitset *set, size_t ncells)
{
	set->val = realloc(set->val, ncells * BITSET_CELL_SIZE_BYTES);
	for (size_t i = set->ncells; i < ncells; ++i) {
		// Clear newly allocated data
		set->val[i] = 0;
	}
	set->ncells = ncells;
	return 0;
}

int BitsetFree(Bitset *s)
{
	if (s->val) {
		free(s->val);
		s->ncells = 0;
	}
	return 0;
}

int BitsetIsSet(Bitset *set, size_t n)
{
	size_t cindex = n / (BITSET_CELL_SIZE_BYTES * 8);
	if (cindex >= set->ncells) return -1;

	size_t cn = n % (BITSET_CELL_SIZE_BYTES * 8);
	if (set->val[cindex] & ((size_t)1<<cn)) return 1;
	return 0;
}

int BitsetSet(Bitset *set, size_t n)
{
	size_t cindex = n / (BITSET_CELL_SIZE_BYTES * 8);
	if (cindex >= set->ncells) {
		BitsetSize(set, cindex+1);
	}
	size_t cn = n % (BITSET_CELL_SIZE_BYTES * 8);
	set->val[cindex] |= (size_t)1<<cn;
	return 1;
}

int BitsetReset(Bitset *set, size_t n)
{
	size_t cindex = n / 64;
	if (cindex >= set->ncells) {
		BitsetSize(set, cindex+1);
	}
	set->val[cindex] &= ~((size_t)1<<n);
	return 0;
}

#endif // BITSET_IMPLEMENTATION
#endif // __BITSET_H__
