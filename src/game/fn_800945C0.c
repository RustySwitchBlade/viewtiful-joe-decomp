#include "game.h"
#include "game_entity.h"

extern u8 lbl_8021C41C[];
void fn_800A3E34(void *, s32, s32, s32, s32, s32);
void fn_800DDA94(void *, void *, s32);
GameEntity *fn_800C503C(s16, s8, s32, s32);
void fn_800C52FC(void *, s32, s32, s32, s32, f32, f32, f32, f32);

void fn_800945C0(GameEntity *e) {
    GameEntity *object;
    fn_800A3E34(e, 30000, 1, 0, 0, 0);
    e->flags8C &= ~0x700;
    e->flags8C &= ~0x3000;
    e->flags8C |= 0x18000;
    fn_800DDA94(e, lbl_8021C41C, 1);
    object = fn_800C503C(0x125, 0, *(s32 *)((u8 *)e + 0x84), 0);
    if (object != 0) {
        *(GameEntity **)((u8 *)e + 0xFE0) = object;
        fn_800C52FC(object, 0, 0xC0, 0x10, 0, 1.0f, 1.0f, 0.0f, 0.0f);
        *(f32 *)((u8 *)object + 0x40) = -10.0f;
        *(f32 *)((u8 *)object + 0x44) = 120.0f;
    }
    *(s16 *)((u8 *)e + 0xA2) = 0;
    *(f32 *)((u8 *)e + 0xAC) = 360.0f;
    e->kind90++;
}
