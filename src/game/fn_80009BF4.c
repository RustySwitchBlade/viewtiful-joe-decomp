#include "game.h"

/* A four-cornered draw object: one color word per corner. */
typedef struct Polygon {
    u8 pad0[0x10];
    u32 flags10;
    s32 kind14;
    GameVec3 vertices[4];
    u32 colors[4];
    u8 pad58[4];
    s32 value5C;
    s16 value60;
} Polygon;

/* Sets the low three bits of flags10 and kind 3, stores the four corners and their colors and the last two arguments,
   and returns the object. */
Polygon *fn_80009BF4(Polygon *polygon, const GameVec3 *a, const GameVec3 *b, const GameVec3 *c, const GameVec3 *d,
                     u32 color0, u32 color1, u32 color2, u32 color3, s32 value60, s32 value5C)
{
    polygon->flags10 |= 7;
    polygon->kind14 = 3;
    polygon->value60 = value60;
    polygon->value5C = value5C;
    polygon->vertices[0] = *a;
    polygon->vertices[1] = *b;
    polygon->vertices[2] = *c;
    polygon->vertices[3] = *d;
    polygon->colors[0] = color0;
    polygon->colors[1] = color1;
    polygon->colors[2] = color2;
    polygon->colors[3] = color3;
    return polygon;
}
