#include "game.h"

/* A sprite placed by fn_80009384 (lbl_8020E4D8). */
typedef struct {
    s16 x, y;
    s32 id;
    u32 flags;
    s16 dx, dy; /* from x, y to the second sprite of flags 1, 4 and 8 */
} CardSprite;

typedef struct {
    u8 pad0[0xE];
    s16 wordE;
    u8 pad10[0x34 - 0x10];
    s32 index;
    u8 pad38[0x68 - 0x38];
    s32 slot;
} CardMenu;

/* A sprite object (fn_800C5228). */
typedef struct {
    u8 pad0[0xA8];
    f32 redA8;
    f32 greenAC;
    f32 blueB0;
} Sprite;

extern CardMenu *lbl_80338100;
extern CardSprite lbl_8020E4D8[];

Sprite *fn_80009314(s32 id, f32 x, f32 y, s32 parent);

/* Creates sprite n of lbl_8020E4D8 and the further sprites its flags ask for. */
void fn_80009384(s32 n)
{
    s8 offset[4] = {0, -1, -2, -1};
    Sprite *sprite;
    s32 id;
    s32 shift;
    f32 x, y;

    lbl_80338100->wordE = 1;
    sprite = fn_80009314(lbl_8020E4D8[n].id, lbl_8020E4D8[n].x, lbl_8020E4D8[n].y, 0xB);
    if (lbl_8020E4D8[n].flags & 0x10) {
        sprite->redA8 = sprite->greenAC = sprite->blueB0 = 128.0f;
    }
    if (lbl_8020E4D8[n].flags & 1) {
        id = 0x352;
        x = lbl_8020E4D8[n].x + lbl_8020E4D8[n].dx;
        y = lbl_8020E4D8[n].y + lbl_8020E4D8[n].dy;
        if (lbl_80338100->index == 0) {
            id = 0x351;
        }
        fn_80009314(id, x, y, 0xB);
    }
    if (lbl_8020E4D8[n].flags & 0x100) {
        shift = offset[lbl_803381B0->frameCount & 3] + 0x1A;
        fn_80009314(0x36D, 250.0f, lbl_8020E4D8[n].y + shift, 0xB);
    }
    if (lbl_8020E4D8[n].flags & 0x200) {
        shift = offset[lbl_803381B0->frameCount & 3] + 0x34;
        fn_80009314(0x36D, 250.0f, lbl_8020E4D8[n].y + shift, 0xB);
    }
    if (lbl_8020E4D8[n].flags & 0x400) {
        shift = offset[lbl_803381B0->frameCount & 3] + 0x9E;
        fn_80009314(0x36D, 250.0f, lbl_8020E4D8[n].y + shift, 0xB);
    }
    if (lbl_8020E4D8[n].flags & 4) {
        x = lbl_8020E4D8[n].x + lbl_8020E4D8[n].dx;
        y = lbl_8020E4D8[n].y + lbl_8020E4D8[n].dy;
        fn_80009314(lbl_80338100->slot + 0x363, x, y, 0xB);
    }
    if (lbl_8020E4D8[n].flags & 8) {
        x = lbl_8020E4D8[n].x + lbl_8020E4D8[n].dx;
        y = lbl_8020E4D8[n].y + lbl_8020E4D8[n].dy;
        fn_80009314(lbl_80338100->slot + 0x363, x, y, 0xB);
    }
}
