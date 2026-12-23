#include "game.h"

typedef struct TexObj { u32 words[8]; } TexObj;

/* One of the pieces fn_801ADAB4 moves. */
typedef struct Piece {
    s16 x;
    s16 y;
    s16 value4;
    s16 value6;
    u8 pad8[0x4c - 8];
} Piece;
/* The screen-effect work area: only the fields used here. */
typedef struct State {
    u8 pad0[0x2c];
    TexObj textures[3];
    TexObj *texture8C;
    u8 pad90[0xc8 - 0x90];
    u32 colorC8;
    u8 padCC[0xee - 0xcc];
    s16 countEE;
    s16 timer;
    u8 padF2[0x10c - 0xf2];
    s16 started;
    s16 value10E;
    s16 value110;
    s16 value112;
    s16 value114;
    u8 pad116[0x122 - 0x116];
    s16 level122;
    s16 level124;
    s16 level126;
    s16 level128;
    u8 pad12A[0x2b1a4 - 0x12a];
    Piece pieces[256];
} State;

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
typedef union { s16 s16v; u32 u32v; } Pipe;
extern volatile Pipe GXWGFifo[];
static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GXWGFifo[0].s16v = x;
    GXWGFifo[0].s16v = y;
    GXWGFifo[0].s16v = z;
}
static inline void GXColor1u32(u32 color) {
    GXWGFifo[0].u32v = color;
}

extern State *lbl_80338248;

void fn_801A9BEC(s32, TexObj *, void *, s32);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s16, s16, s16, s16, s16, s16, s16, s16);
void fn_800E2288(void);
void fn_801AD060(s32);
void GXBegin(s32, s32, s32);

/* Draws the screen effect that fn_801ADAB4 updates: a copy of the frame buffer moved by (value10E, value110),
   always in mode 0 and only when it has moved in mode 1; a rectangle with the texture at 0x710 moved by
   (value112, value114); a line for each of the first four pieces; and, while the timer runs, a rectangle over
   the whole screen with one of the four levels at each corner. */
void fn_801ADFEC(void *unused, s32 mode)
{
    s32 x = lbl_80338248->value10E;
    s32 y = lbl_80338248->value110;
    s16 step;
    s32 color;
    s16 i;

    if (mode == 0) {
        fn_801A9BEC(1, &lbl_80338248->textures[1], (void *)0x805C8000, 0);
    }
    if (mode == 1 && (x != 0 || y != 0)) {
        fn_801A9BEC(4, &lbl_80338248->textures[1], (void *)0x805C8000, 0);
    }
    fn_801A94E0();
    step = lbl_80338248->countEE % 4;
    color = step < 2 ? 0x200000FF : 0x260606FF;
    if (mode == 0) {
        lbl_80338248->colorC8 = 0x41DFF;
        fn_801A9614(3, color, 1, 0, 1, 4);
        fn_801A9AE4(x, y, x + 0x200, y + 0x1C0, 0, 0, 0x100, 0x100);
    }
    if (mode == 1 && (x != 0 || y != 0)) {
        fn_801A9614(3, -1, 1, 0, 1, 0);
        fn_801A9AE4(x, y, x + 0x200, y + 0x1C0, 0, 0, 0x100, 0x100);
    }
    fn_800E2288();
    lbl_80338248->texture8C = (TexObj *)((u8 *)lbl_803381B0 + 0x710);
    y = lbl_80338248->value114;
    x = lbl_80338248->value112;
    fn_801A9614(0, -0xC0, 4, 5, 0, 0x20);
    fn_801A9AE4(x - 0x40, y - 0x40, x + 0x240, y + 0x200, 0, 0, 0x700, 0x700);
    fn_801A9614(4, 0, 4, 5, 0, 3);
    for (i = 0; i < 4; i++) {
        Piece *piece = &lbl_80338248->pieces[i];
        s16 x0 = piece->x;
        s16 y0 = piece->y;
        s16 x1 = piece->x + piece->value4;
        s16 y1 = piece->y + 0x540;
        s32 level = piece->value6;

        GXBegin(0xA8, 0, 2);
        GXPosition3s16(x0, y0, 0);
        GXColor1u32(level | 0xFFFFFF00);
        GXPosition3s16(x1, y1, 0);
        GXColor1u32(level | 0xFFFFFF00);
    }
    if (lbl_80338248->timer != 0 || lbl_80338248->started != 0) {
        fn_801A9614(4, 0, 4, 5, 0, 3);
        GXBegin(0x98, 0, 4);
        GXPosition3s16(0, 0, 0);
        GXColor1u32(lbl_80338248->level122 | 0xFF000000);
        GXPosition3s16(0x200, 0, 0);
        GXColor1u32(lbl_80338248->level124 | 0xFF000000);
        GXPosition3s16(0, 0x1C0, 0);
        GXColor1u32(lbl_80338248->level126 | 0xFF000000);
        GXPosition3s16(0x200, 0x1C0, 0);
        GXColor1u32(lbl_80338248->level128 | 0xFF000000);
    }
    fn_801AD060(2);
}
