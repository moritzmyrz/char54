#include <stdio.h>

#include "cube.h"

enum { U, R, F, D, L, B };

static const char FACES[] = "URFDLB";

void cube_init(Cube *c)
{
    for (int i = 0; i < STICKERS; i++)
        c->s[i] = FACES[i / 9];
}

int cube_solved(const Cube *c)
{
    for (int i = 0; i < STICKERS; i++)
        if (c->s[i] != c->s[i / 9 * 9])
            return 0;
    return 1;
}

static void print_row(const Cube *c, int face, int row)
{
    for (int col = 0; col < 3; col++)
        printf("%c ", c->s[face * 9 + row * 3 + col]);
}

/* Unfolded net: U on top, L F R B across the middle, D at the bottom. */
void cube_print(const Cube *c)
{
    static const int middle[] = { L, F, R, B };

    for (int row = 0; row < 3; row++) {
        printf("%6s", "");
        print_row(c, U, row);
        putchar('\n');
    }
    for (int row = 0; row < 3; row++) {
        for (int i = 0; i < 4; i++)
            print_row(c, middle[i], row);
        putchar('\n');
    }
    for (int row = 0; row < 3; row++) {
        printf("%6s", "");
        print_row(c, D, row);
        putchar('\n');
    }
}
