#include "game.h"

/* Partial: the object lbl_80338248 points at, inside the game object. */
typedef struct State {
    u8 pad0[0x1A0];
    u8 images[6][0x1000][2]; /* 0x1A0: indirect textures, two bytes per cell */
    f32 heights[3][0x1000];  /* 0xC1A0: 64 by 64 each */
    f32 *current;            /* 0x181A0: the height field written last (fn_801A94E0.c) */
} State;

extern State *lbl_80338248;

/* Sets every cell of the indirect textures to 0x80 and every height to 0, and makes the first height field the
   current one. */
void fn_801A9400(void)
{
    s16 i;
    s16 j;
    s16 k;

    lbl_80338248 = (State *)((u8 *)lbl_803381B0 + 0xDF20);
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 0x1000; j++) {
            lbl_80338248->images[i][j][0] = 0x80;
            lbl_80338248->images[i][j][1] = 0x80;
        }
    }
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 64; i++) {
            for (j = 0; j < 64; j++) lbl_80338248->heights[k][i * 64 + j] = 0.0f;
        }
    }
    lbl_80338248->current = lbl_80338248->heights[0];
}
