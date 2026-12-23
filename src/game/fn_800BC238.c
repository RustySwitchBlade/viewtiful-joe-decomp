#include "game.h"

extern const f32 lbl_801FFFE0[];
extern const f32 lbl_801FFFE4[];
extern const u8 lbl_8021F078[];
extern const u8 lbl_8021F0B0[];
extern void fn_800DD9A0(GameEntity *, const void *);
extern void fn_801A8D30(GameEntity *, f32);
extern void fn_800FE8C0(GameEntity *, s32, s32);

void fn_800BC238(GameEntity *e) {
    e->flags8C &= 0xFFFFF8FF;
    e->flags8C |= 0x00100000;
    e->value2E8 = lbl_801FFFE0[0];
    *(s16 *)((u8 *)e + 0xFAC) = 0xFA0;
    e->flags7A8 |= 0x100;
    fn_800DD9A0(e, lbl_8021F078);
    fn_800DD9A0(e, lbl_8021F0B0);
    fn_801A8D30(e, lbl_801FFFE4[0]);
    fn_800FE8C0(e, 1, 0);
}
