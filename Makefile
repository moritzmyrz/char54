CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -pedantic -O2

char54: main.c cube.c cube.h
	$(CC) $(CFLAGS) -o $@ main.c cube.c

clean:
	rm -f char54

.PHONY: clean
