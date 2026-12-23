#include "game.h"

void fn_800E348C(GameEntity *, int, int, int, int);
void fn_800E36CC(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);

void fn_8000F8C4(GameEntity *entity) {
    u8 *e = (u8 *)entity;
    u32 mode = *(u16 *)(e + 0x98) & 3;
    f32 delta = *(f32 *)((u8 *)lbl_803381B0 + 0x52484);
    register s32 state __asm__("r11") = e[0x92];
    u32 modeState = mode + 2;

    switch (state) {
    case 0: {
        u32 flags = *(u32 *)(e + 0x7A8);
        *(f32 *)(e + 0xA4) = 130.0f;
        e[0x93] = modeState;
        *(u32 *)(e + 0x7A8) = flags & 0xFFFFFFEF;
        *(u32 *)(e + 0x8C) |= 0x8000;
        *(f32 *)(e + 0x7EC) = 3.2f;
    }
    case 1:
        fn_800E348C(entity, 4, mode, 0, e[0x93]);
        *(u8 *)(e + 0x7E7) = 1;
        *(u32 *)(e + 0x7E8) = 0x80000000;
        *(f32 *)(e + 0x64) -= 25.0f;
        e[0x92] = 2;
    case 2:
        fn_800E36CC(entity);
        if (!(*(f32 *)(e + 0x64) <= *(f32 *)(e + 0x2D4))) goto advance;
        if (*(u8 *)(e + 0x7E7) != 0) goto advance;
        if (!(*(f32 *)(e + 0x7EC) <= 0.0f)) goto advance;
        fn_800FE8C0(entity, 1, 1);
        break;
    default:
        return;
    }
    return;
advance:
    *(f32 *)(e + 0x7EC) += delta * 0.7f;
}