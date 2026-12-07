# Bitset
A simple implementation of Bitset

## Info
`bitset.h` is an STB style single-header library that provides implementation of
a dynamic bitset. It grows as required while also providing __Pre-Sizing__ (to
avoid allocations).

The zero value of `Bitset` is ready to use, no initialization
necessary. `free`ing however is necessary to release acquired memory.

## Example
```c
	Bitset b = {0};
	BitsetSet(&b, 156);
	printf("%d\n", BitsetIsSet(&b, 156)); // prints 1
	printf("%d\n", BitsetIsSet(&b, 26));  // prints 0
	BitsetFree(&b);
```

## Operations
Some basic operations are supported as of now.

1. Set (`BitsetSet`): Sets a particular value (resizing if neccessary)
2. Reset (`BitsetReset`): Resets a particular value (resizing if neccessary)
3. IsSet (`BitsetIsSet`): Checks wheter a particular value is set
   Returns:
   - `1` if set
   - `0` if reset
   - `-1` if it falls outside of current size
4. Size (`BitsetSize`): Sizes the bitset
   This can be used to pre-allocate required memory, if the range of the values
   to check is known in advance