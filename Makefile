CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -pedantic -O2

SRC = cube.c moves.c
HDR = cube.h moves.h

char54: main.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $@ main.c $(SRC)

test_cube: test.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $@ test.c $(SRC)

test: test_cube
	./test_cube

clean:
	rm -f char54 test_cube

.PHONY: test clean
