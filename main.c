#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <unistd.h>

#include "cube.h"
#include "moves.h"

#define MAX_MOVES 256

int main(int argc, char **argv)
{
    Cube cube;
    Move moves[MAX_MOVES];

    cube_init(&cube);
    for (int i = 1; i < argc; i++) {
        int n = moves_parse(argv[i], moves, MAX_MOVES);

        if (n < 0) {
            fprintf(stderr, "char54: cannot read moves: %s\n", argv[i]);
            return 1;
        }
        moves_apply(&cube, moves, n);
    }
    cube_print(&cube, isatty(STDOUT_FILENO));
    return 0;
}
