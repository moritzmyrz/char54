#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "cube.h"
#include "moves.h"

#define MAX_MOVES 256
#define SCRAMBLE_LENGTH 25
#define MAX_UNDO 1000

/* The cube before each command, oldest first. Full means the oldest is lost. */
static Cube history[MAX_UNDO];
static int history_len;

static void remember(const Cube *cube)
{
    if (history_len == MAX_UNDO) {
        memmove(history, history + 1, sizeof history - sizeof history[0]);
        history_len--;
    }
    history[history_len++] = *cube;
}

/* Runs one command or move sequence. Returns 0 if it could not be read. */
static int run(Cube *cube, const char *text)
{
    Move moves[MAX_MOVES];
    int n;

    if (strcmp(text, "undo") == 0) {
        if (history_len > 0)
            *cube = history[--history_len];
        else
            puts("Nothing to undo.");
        return 1;
    }
    if (strcmp(text, "reset") == 0) {
        remember(cube);
        cube_init(cube);
        return 1;
    }
    if (strcmp(text, "scramble") == 0) {
        n = SCRAMBLE_LENGTH;
        moves_scramble(moves, n);
        moves_print(moves, n);
    } else {
        n = moves_parse(text, moves, MAX_MOVES);
    }
    if (n < 0) {
        fprintf(stderr, "char54: cannot read moves: %s\n", text);
        return 0;
    }
    if (n > 0)
        remember(cube);
    moves_apply(cube, moves, n);
    return 1;
}

static void play(Cube *cube, int color)
{
    char line[1024];

    puts("Moves: U R F D L B, with ' or 2. Also: scramble, undo, reset, quit.");
    cube_print(cube, color);
    for (;;) {
        printf("> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            putchar('\n');
            return;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if (strcmp(line, "quit") == 0)
            return;
        if (!run(cube, line))
            continue;
        cube_print(cube, color);
        if (cube_solved(cube))
            puts("Solved.");
    }
}

int main(int argc, char **argv)
{
    Cube cube;
    int color = isatty(STDOUT_FILENO);

    srand((unsigned)time(NULL));
    cube_init(&cube);
    if (argc == 1) {
        play(&cube, color);
        return 0;
    }
    for (int i = 1; i < argc; i++)
        if (!run(&cube, argv[i]))
            return 1;
    cube_print(&cube, color);
    return 0;
}
