#ifndef MOVES_H
#define MOVES_H

#include "cube.h"

typedef struct {
    int face;  /* U R F D L B */
    int turns; /* clockwise quarter turns, 1 to 3 */
} Move;

/* Returns the number of moves read, or -1 on bad input or more than max. */
int moves_parse(const char *text, Move *out, int max);
void moves_apply(Cube *c, const Move *moves, int n);

#endif
