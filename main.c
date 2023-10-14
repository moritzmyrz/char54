#include <stdio.h>

#include "cube.h"

int main(void)
{
    Cube cube;

    cube_init(&cube);
    printf("%.*s\n", STICKERS, cube.s);
    return 0;
}
