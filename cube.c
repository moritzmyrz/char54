#include <stdio.h>

#include "cube.h"

static const char FACES[] = "URFDLB";

void cube_init(Cube *c)
{
    for (int i = 0; i < STICKERS; i++)
        c->s[i] = FACES[i / 9];
}

/* Move the sticker at p[0] to p[1], p[1] to p[2], p[2] to p[3], p[3] to p[0]. */
static void cycle(Cube *c, const int p[4])
{
    char last = c->s[p[3]];

    for (int i = 3; i > 0; i--)
        c->s[p[i]] = c->s[p[i - 1]];
    c->s[p[0]] = last;
}

/* The stickers around the edge of a face, moved by a clockwise quarter turn. */
static const int SIDES[1][3][4] = {
    [U] = { { 18, 36, 45, 9 }, { 19, 37, 46, 10 }, { 20, 38, 47, 11 } },
};

/* Clockwise quarter turn, as seen looking straight at the face. */
void cube_turn(Cube *c, int face)
{
    int o = face * 9;
    const int corners[4] = { o, o + 2, o + 8, o + 6 };
    const int edges[4] = { o + 1, o + 5, o + 7, o + 3 };

    cycle(c, corners);
    cycle(c, edges);
    for (int i = 0; i < 3; i++)
        cycle(c, SIDES[face][i]);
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
