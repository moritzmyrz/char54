#include "cube.h"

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
