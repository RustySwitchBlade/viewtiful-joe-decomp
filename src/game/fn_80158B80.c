#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x9C];
    s16 count9C;
    s16 count9E;
    s16 valueA0;
    s16 valueA2;
    f32 valueA4;
    f32 valueA8;
    f32 valueAC;
    f32 valueB0;
    u8 padB4[0xD4 - 0xB4];
    s32 valueD4;
    u8 padD8[0x19C - 0xD8];
    u8 value19C;
    u8 pad19D[0x1A0 - 0x19D];
    s16 values1A0[16];
} Ctl;

/* Clears the controller's working fields. */
void fn_80158B80(Ctl *e)
{
    s16 i;

    e->count9C = 0;
    e->count9E = 0;
    e->valueA0 = 0;
    e->valueA2 = 0;
    e->valueA4 = 0.0f;
    e->valueA8 = 0.0f;
    e->valueAC = 0.0f;
    e->valueB0 = 0.0f;
    e->valueD4 = 0;
    e->value19C = 0;
    for (i = 0; i < 16; i++) {
        e->values1A0[i] = 0;
    }
}
