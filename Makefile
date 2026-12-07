CC=gcc
FLAGS=-Werror -Wall -Wextra

.PHONY: all
all: test example

clean:
	rm ./test
	rm ./example

test: test.c bitset.h
	$(CC) $(FLAGS) -o test test.c
	./test

example: example.c bitset.h
	$(CC) $(FLAGS) -o example example.c
