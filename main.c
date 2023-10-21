#include "cube.h"

int main(void)
{
    Cube cube;

    cube_init(&cube);
    cube_turn(&cube, U);
    cube_print(&cube);
    return 0;
}
