#include "game.h"
#include "game_entity.h"

void fn_800987A0(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
        e->flags8C &= ~4;
    } else {
        e->flags8C |= 4;
    }
    if ((e->valueA4 += dt) >= 1.0f) {
        u8 n;
        u8 *bits;
        e->flags17C &= ~0x78000000;
        n = e->state93 + 1;
        bits = (u8 *)&e->flags17C;
        *(u32 *)(bits + ((n >> 5) << 2)) |= 0x80000000U >> (n & 0x1F);
        e->valueA4 = 0.0f;
        e->state93 = (e->state93 + 1) & 3;
    }
    if ((e->valueA8 += dt) >= 3.0f) {
        e->valueA8 = 0.0f;
    }
}
