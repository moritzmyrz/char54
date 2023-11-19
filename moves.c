#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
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

/*
 * Never turn the same face twice in a row. Opposite faces (three apart) do
 * not affect each other, so they only follow each other in one order: that
 * also rules out wasted runs like U D U.
 */
void moves_scramble(Move *out, int n)
{
    for (int i = 0; i < n; i++) {
        int face;

        do {
            face = rand() % 6;
        } while (i > 0 && (face == out[i - 1].face ||
                           face == out[i - 1].face - 3));
        out[i].face = face;
        out[i].turns = 1 + rand() % 3;
    }
}

void moves_print(const Move *moves, int n)
{
    static const char *const suffix[] = { "", "", "2", "'" };

    for (int i = 0; i < n; i++)
        printf("%s%c%s", i ? " " : "", LETTERS[moves[i].face],
               suffix[moves[i].turns]);
    putchar('\n');
}
