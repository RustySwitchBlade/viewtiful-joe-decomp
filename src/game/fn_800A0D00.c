#include "game.h"
GameEntity *fn_800C503C(s16, s8, s32, s32);
void fn_800C52FC(void *, s32, s32, s32, s32, f32, f32, f32, f32);
GameEntity *fn_800A0D00(void *owner, const GameVec3 *position, f32 scale, s32 arg3) {
    GameEntity *object;
    object = fn_800C503C(6, 0x2C, *(s32 *)((u8 *)owner + 0x84), arg3);
    if (object != 0) {
        fn_800C52FC(object, 0, 0xFF, 0x10, 0, 1.0f, scale, 0.0f, 0.0f);
        *(GameVec3 *)((u8 *)object + 0x40) = *position;
        *(f32 *)((u8 *)object + 0x238) = 80.0f;
    }
    return object;
}
