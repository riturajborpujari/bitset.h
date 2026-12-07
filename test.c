#include <assert.h>

#define BITSET_IMPLEMENTATION
#include "bitset.h"

int main()
{
	Bitset s = {0};

	// Pre-Sizing bitset
	assert(BitsetSize(&s, 1) == 0);
	assert(s.ncells == 1);

	// Test for 32
	assert(BitsetIsSet(&s, 32) == 0);
	assert(BitsetSet(&s, 32) == 1);
	assert(BitsetIsSet(&s, 32) == 1);
	// Setting 32 should NOT require resizing since presized
	assert(s.ncells == 1);

	// Test for 180, should require resizing
	assert(BitsetIsSet(&s, 180) == -1);
	assert(BitsetSet(&s, 180) == 1);
	assert(BitsetIsSet(&s, 180) == 1);
	assert(BitsetReset(&s, 180) == 0);
	assert(BitsetIsSet(&s, 180) == 0);
	assert(s.ncells == 3);

	// Test for 120 which should NOT require resizing since it falls in lower
	// cell than 180
	assert(BitsetIsSet(&s, 120) == 0);
	assert(BitsetSet(&s, 120) == 1);
	assert(BitsetIsSet(&s, 120) == 1);
	assert(s.ncells == 3);

	assert(BitsetFree(&s) == 0);
	
	return 0;
}
