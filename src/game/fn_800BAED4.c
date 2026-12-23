#include "game.h"

extern const f32 lbl_801FFF60[];
extern void fn_800A3E34(GameEntity *, s32, s32, s32, s32, s32);

void fn_800BAED4(GameEntity *e) {
    register u8 next __asm__("r9");

    fn_800A3E34(e, 0x7530, 1, 0, 0, 0);
    e->flags8C &= 0xFFFFF8FF;
    e->flags8C &= 0xFFFFCFFF;
    e->flags8C |= 0x00010000;
    e->flags8C &= 0xFFFFFFFB;
    e->value7B4 = lbl_801FFF60[0];
    next = e->kind90 + 1;
    e->kind90 = next;
}
