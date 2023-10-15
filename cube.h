#ifndef CUBE_H
#define CUBE_H

#define STICKERS 54

/*
 * Nine stickers per face, faces in the order U R F D L B, each face read
 * left to right, top to bottom. A sticker holds the letter of the face it
 * belongs to when the cube is solved.
 */
typedef struct {
    char s[STICKERS];
} Cube;

void cube_init(Cube *c);
int cube_solved(const Cube *c);
void cube_print(const Cube *c);

#endif
