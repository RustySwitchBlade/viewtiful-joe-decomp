#include "game.h"

extern const f32 lbl_801FFD8C[];
extern const f32 lbl_801FFD90[];
extern const f32 lbl_801FFD94[];
extern const f32 lbl_801FFD98[];
extern const f32 lbl_801FFD9C[];
extern const f32 lbl_801FFDA0[];
extern const f32 lbl_801FFDA4[];
extern const f32 lbl_801FFDA8[];
extern const f32 lbl_801FFDAC[];
extern void fn_800FE8C0(GameEntity *, s32, s32);
extern GameWorldObject *fn_800C503C(s32, s32, s32, s32);
extern s32 fn_80129E1C(GameEntity *, s32, s32);

void fn_800B87F0(GameEntity *e) {
    GameEntity *child;
    GameWorldObject *object;
    f32 dt;
    f32 timer;
    f32 limit;
    u32 flags;
    register f32 c90 __asm__("fr10");
    register f32 c94 __asm__("fr11");
    register f32 c98 __asm__("fr0");
    register f32 c9c __asm__("fr13");
    register f32 ca0 __asm__("fr12");

    child = *(GameEntity **)((u8 *)e + 0x250);
    dt = lbl_803381B0->value52484;
    if (child == 0) {
        fn_800FE8C0(e, 3, 0);
        return;
    }
    timer = *(f32 *)((u8 *)e + 0xB0) + dt;
    *(f32 *)((u8 *)e + 0xB0) = timer;
    limit = lbl_801FFD8C[0];
    if (timer > limit) {
        object = fn_800C503C(0x823C, 1, *(s32 *)((u8 *)e + 0x84), 0);
        if (object != 0) {
            flags = *(u32 *)((u8 *)object + 0xD0);
            c90 = lbl_801FFD90[0];
            c94 = lbl_801FFD94[0];
            c98 = lbl_801FFD98[0];
            c9c = lbl_801FFD9C[0];
            ca0 = lbl_801FFDA0[0];
            *(f32 *)((u8 *)object + 0x5C) = c9c;
            *(u32 *)((u8 *)object + 0xD0) = flags | 0x2000;
            *(f32 *)((u8 *)object + 0x40) = c90;
            *(f32 *)((u8 *)object + 0x44) = c94;
            *(f32 *)((u8 *)object + 0x98) = c98;
            *(f32 *)((u8 *)object + 0x9C) = ca0;
            if (*(f32 *)((u8 *)child + 0x70) > lbl_801FFDA4[0]) {
                *(f32 *)((u8 *)object + 0x60) = limit;
                *(u32 *)((u8 *)object + 0xD0) = flags | 0x2004;
            } else {
                *(f32 *)((u8 *)object + 0x60) = lbl_801FFDA8[0];
            }
        }
        *(f32 *)((u8 *)e + 0xB0) = lbl_801FFDAC[0];
        fn_80129E1C(e, 0, 0);
    }
}
