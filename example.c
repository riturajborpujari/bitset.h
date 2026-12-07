#include <stdio.h>

#define BITSET_IMPLEMENTATION
#include "bitset.h"

int first_repeating_number_at(int xs[], size_t len)
{
	Bitset occurences = {0};
	for (size_t i = 0; i < len; ++i) {
		if (BitsetIsSet(&occurences, xs[i]) == 1) return i;
		BitsetSet(&occurences, xs[i]);
	}
	return -1;
}

int first_repeating_char_at(const char *text)
{
	Bitset occurences = {0};
	for (size_t i = 0; text[i] != '\0'; ++i) {
		if (BitsetIsSet(&occurences, (int)text[i]) == 1) return i;
		BitsetSet(&occurences, text[i]);
	}
	return -1;
}

int main()
{
	// prints 6: first repeating number at index 6
	int xs[] = {23, 12, 45, 21, 85, 27, 21, 76, 23};
	printf("%d\n", first_repeating_number_at(xs, 9));

	// prints -1: no repeating number
	int xs2[] = {23, 12, 45, 21, 85, 27};
	printf("%d\n", first_repeating_number_at(xs2, 6));

	// prints 3: 'l' is repeating
	printf("%d\n", first_repeating_char_at("hello, world"));

	// prints -1: No repeating character
	printf("%d\n", first_repeating_char_at("mouse"));
}
