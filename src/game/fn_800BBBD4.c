#include "game.h"

typedef struct Child {
    u8 pad0[0x9C];
    f32 v9C;
    u8 padA0[4];
    u8 stateA4;
    u8 padA5[0xC4 - 0xA5];
    f32 vC4;
    u8 padC8[8];
    u32 flagsD0;
    s16 vD4;
    u8 padD6[0x10C - 0xD6];
    u32 v10C;
} Child;

extern const f32 lbl_801FFFC4[];
extern const f32 lbl_801FFFC8[];
extern s32 fn_80129E1C(GameEntity *, s32, s32);

void fn_800BBBD4(GameEntity *e) {
    s32 i;

    for (i = 0; i < 5; i++) {
        Child **items = (Child **)((u8 *)e + 0xFE0);
        Child *item = items[i];
        if (item != 0) {
            item->vC4 = lbl_801FFFC4[0];
            item->v10C = 0x01040100;
            item->vD4 = 0;
            item->v9C = lbl_801FFFC8[0];
            item->flagsD0 &= ~0x2000;
            item->stateA4 = 2;
        }
        items[i] = 0;
    }
    fn_80129E1C(e, 5, 0);
    e->flags8C &= 0xFFFF6FFF;
    e->flags7A8 |= 0x80000000;
}
