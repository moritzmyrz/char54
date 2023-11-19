#include <stdio.h>
#include <string.h>

#include "cube.h"
#include "moves.h"

static int failures;

static void check(int ok, const char *what)
{
    if (!ok) {
        printf("FAIL: %s\n", what);
        failures++;
    }
}

/* How many times a sequence must be repeated before the cube is solved again. */
static int order(const char *text)
{
    Cube c;
    Move moves[64];
    int n = moves_parse(text, moves, 64);
    int count = 0;

    if (n < 1)
        return -1;
    cube_init(&c);
    do {
        moves_apply(&c, moves, n);
        count++;
    } while (!cube_solved(&c) && count < 2000);
    return count;
}

static void check_order(const char *text, int want)
{
    int got = order(text);

    if (got != want) {
        printf("FAIL: order of %s is %d, want %d\n", text, got, want);
        failures++;
    }
}

int main(void)
{
    Cube c;
    Move m[4];
    Move s[1000];
    int clean = 1;

    cube_init(&c);
    check(cube_solved(&c), "a new cube is solved");
    cube_turn(&c, F);
    check(!cube_solved(&c), "one turn unsolves it");
    check(memcmp(c.s, "UUUUUULLL" "URRURRURR" "FFFFFFFFF"
                      "RRRDDDDDD" "LLDLLDLLD" "BBBBBBBBB", STICKERS) == 0,
          "F moves the right stickers");

    check_order("U", 4);
    check_order("R", 4);
    check_order("F", 4);
    check_order("D", 4);
    check_order("L", 4);
    check_order("B", 4);
    check_order("R2", 2);
    check_order("R R'", 1);

    /* Known orders from cube theory. These break if any face is wired wrong. */
    check_order("R U R' U'", 6);
    check_order("R U", 105);
    check_order("R U2 D' B D'", 1260);
    /* T permutation */
    check_order("R U R' U' R' F R2 U' R' U' R U R' F'", 2);
    /* superflip */
    check_order("U R2 F B R B2 R U2 L B2 R U' D' R2 F R' L B2 U2 F2", 2);

    check(moves_parse("", m, 4) == 0, "empty input is no moves");
    check(moves_parse("RU'F2", m, 4) == 3, "spaces are optional");
    check(m[1].face == U && m[1].turns == 3, "U' is three quarter turns");
    check(moves_parse("R X", m, 4) == -1, "unknown face is rejected");
    check(moves_parse("R 2", m, 4) == -1, "stray digit is rejected");
    check(moves_parse("R U R U R", m, 4) == -1, "too many moves are rejected");

    moves_scramble(s, 1000);
    for (int i = 1; i < 1000; i++)
        if (s[i].face == s[i - 1].face ||
            (i > 1 && s[i].face == s[i - 2].face &&
             s[i].face % 3 == s[i - 1].face % 3))
            clean = 0;
    check(clean, "scrambles have no redundant turns");

    if (failures == 0)
        puts("all tests passed");
    return failures != 0;
}
