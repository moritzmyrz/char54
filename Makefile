CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -pedantic -O2

SRC = cube.c moves.c
HDR = cube.h moves.h

char54: main.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $@ main.c $(SRC)

clean:
	rm -f char54

.PHONY: clean
