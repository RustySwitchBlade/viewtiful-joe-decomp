#include "game.h"
GameEntity *fn_800F49B4(s32);
void fn_8018A744(s32, s32);
void fn_8019CF9C(s32);
void fn_8013B644(s32 arg) {
    GameEntity *object = fn_800F49B4(0xBA);
    register u8 *game __asm__("r10") = (u8 *)lbl_803381B0;
    (*(f32 *)((u8 *)object + 0x188)) = -2200.0f;
    lbl_802C6280.flags8C |= 0x1000;
    lbl_802C6280.flags7A8 &= ~0x20;
    *(u32 *)(game + 0x118) |= 0x04000000;
    fn_8018A744(arg, 1);
    fn_8019CF9C(arg);
}
