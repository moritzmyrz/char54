#include <ctype.h>
#include <string.h>

#include "moves.h"

static const char LETTERS[] = "URFDLB";

int moves_parse(const char *text, Move *out, int max)
{
    int n = 0;

    while (*text) {
        const char *face;
        int turns = 1;

        if (isspace((unsigned char)*text)) {
            text++;
            continue;
        }
        face = strchr(LETTERS, *text++);
        if (!face || n == max)
            return -1;
        if (*text == '2') {
            turns = 2;
            text++;
        }
        if (*text == '\'') {
            turns = 4 - turns;
            text++;
        }
        out[n].face = (int)(face - LETTERS);
        out[n].turns = turns;
        n++;
    }
    return n;
}

void moves_apply(Cube *c, const Move *moves, int n)
{
    for (int i = 0; i < n; i++)
        for (int t = 0; t < moves[i].turns; t++)
            cube_turn(c, moves[i].face);
}
