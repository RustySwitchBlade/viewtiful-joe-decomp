#include "game.h"

GameEntity *fn_800C503C(s16, s8, s32, s32);

void fn_8009A450(void *arg0, s32 mode) {
    u8 *e = (u8 *)arg0;
    GameEntity *object;
    s32 id;

    id = 0x11F;
    if (mode == 0)
        id = 0x11C;
    object = fn_800C503C(id, 0, *(s32 *)(e + 0x84), 0);
    *(GameEntity **)(e + 0xFE4) = object;
    if (object != 0) {
        *(s16 *)((u8 *)object + 0xD4) = -1;
        *(f32 *)((u8 *)object + 0x98) = 6.0f;
        *(f32 *)((u8 *)object + 0x238) = 80.0f;
        *(u32 *)((u8 *)object + 0x10C) = 0x01040100;
        if (mode == 0) {
            *(f32 *)((u8 *)object + 0xB0) = 0.0f;
            *(f32 *)((u8 *)object + 0xB4) = 128.0f;
        }
        *(GameEntity **)(e + 0xFE4) = object;
    }
}
